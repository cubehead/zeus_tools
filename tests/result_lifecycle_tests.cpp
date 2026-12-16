#include "app_controller.h"
#include "components/input.h"
#include "core/platform/async.h"

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <thread>

// Normally supplied by the window runner. This test deliberately has no window.
namespace app::detail { void requestFullPaint() {} }

namespace {
void expect(bool condition, const char* message) {
    if (condition) return;
    std::cerr << message << '\n';
    std::exit(1);
}

template<class Predicate>
void dispatch_until(Predicate ready) {
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
    while (!ready() && std::chrono::steady_clock::now() < deadline) {
        core::async::dispatchReady();
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    expect(ready(), "timed out waiting for result");
}
}

int main() {
    {
        core::dsl::Ui ui;
        ui.begin();
        int copies = 0;
        components::input(ui, "key").size(200, 30).password().undoByteBudget(0)
            .onCopy([&] { ++copies; }).build();
        const auto* hit = ui.find("key.hit");
        expect(hit && hit->onTextInput && hit->onKeyEvent, "password widget missing");
        core::TextInputEvent paste;
        paste.pasteText = "示例";
        hit->onTextInput(paste);
        core::KeyEvent shortcut;
        shortcut.modifiers.control = true;
        shortcut.modifiers.super = true;
        for (auto key : {core::InputKey::A, core::InputKey::C, core::InputKey::X}) {
            shortcut.key = key;
            hit->onKeyEvent(shortcut);
        }
        const auto& field = ui.state<components::input_detail::InputModel::InputState>("key");
        expect(field.selectionStart != field.selectionEnd && field.text == "示例" &&
               field.undoStack.empty() && !copies, "password input must block copy, cut and undo history");
    }
    // Replay the IME event order on the actual EUI input widget.
    for (bool multiline : {false, true}) {
        core::dsl::Ui ui;
        ui.begin();
        std::string value;
        int edits = 0, submits = 0;
        components::input(ui, "ime").size(240, 84).multiline(multiline)
            .onChange([&](const std::string& text) { ++edits; value = text; })
            .onEnter([&] { ++submits; }).build();
        const auto* hit = ui.find("ime.hit");
        expect(hit && hit->onTextInput && hit->onKeyEvent, "missing input event handlers");
        core::TextInputEvent preedit;
        preedit.composing = preedit.compositionChanged = true;
        preedit.compositionText = "ni'hao";
        hit->onTextInput(preedit);
        core::KeyEvent enter;
        enter.key = core::InputKey::Enter;
        hit->onKeyEvent(enter);
        expect(!edits && !submits, "preedit Return must not edit or submit");
        core::TextInputEvent commit;
        commit.text = "你好";
        hit->onTextInput(commit);
        expect(edits == 1 && value == "你好", "candidate must commit exactly once");
        hit->onKeyEvent(enter);
        expect(multiline ? (value == "你好\n" && edits == 2) : (submits == 1 && edits == 1),
               "normal Return must still insert a newline or submit");
    }
    using namespace app::controller;
    auto& app = state();
    app.input_text = "old document";
    analyze_input();
    dispatch_until([] { return result_available(); });
    app.input_text = "new document";
    analyze_input(true);
    expect(analysis_pending() && !result_available() && !app.result.document,
           "editing must retire the old document immediately");
    app.crypto.message_source_index = 1;
    compute_crypto_output(zeus::DigestAlgorithm::Sha256);
    expect(analysis_pending() && !app.result.document, "result digest must not use stale input");
    // Let the worker finish without dispatching its queued UI callback.
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
    while (core::async::running("zeus.process.input") && std::chrono::steady_clock::now() < deadline)
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    expect(core::async::status("zeus.process.input") == core::async::Status::Done,
           "expected queued analysis completion");
    app.crypto.message_source_index = 0;
    compute_crypto_output(zeus::DigestAlgorithm::Sha256);
    expect(result_available() && app.result.document, "explicit input digest must win");
    const auto digest = app.result.document;
    core::async::dispatchReady();
    expect(digest == app.result.document && !analysis_pending(), "automatic analysis replaced digest");

    app.input_text = "data:image/png;base64,"
        "iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAQAAAC1HAwCAAAAC0lEQVR42mP8/x8AAusB9Y9Zr6sAAAAASUVORK5CYII=";
    analyze_input();
    dispatch_until([] { return result_available(); });
    expect(image_preview_pending() && !app.result.preview_pixels, "image details should precede preview");
    const auto original_input = app.input_text;
    app.input_text = "replacement text";
    analyze_input();
    dispatch_until([] { return result_available(); });
    expect(!image_preview_pending() && !app.result.preview_pixels && app.result.image_preview_source.empty(),
           "a retired image must not reappear in the replacement result");
    app.input_text = original_input;
    analyze_input();
    dispatch_until([&] { return result_available() && !image_preview_pending(); });
    expect(app.result.preview_pixels && app.result.binary_data &&
           app.result.image_preview_source.rfind("zeus-preview://", 0) == 0,
           "preview must decode shared binary bytes and publish a short render key");

    app.input_text = "obsolete input";
    analyze_input(true);
    app.input_text.clear();
    analyze_input();
    core::async::dispatchReady();
    expect(!result_available() && !analysis_pending(), "clearing input must cancel pending work");
    core::async::shutdown();
}
