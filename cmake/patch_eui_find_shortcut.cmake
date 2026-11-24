if(NOT DEFINED SOURCE_DIR OR NOT IS_DIRECTORY "${SOURCE_DIR}")
    message(FATAL_ERROR "SOURCE_DIR must point to an EUI-NEO checkout")
endif()

function(zeus_replace_once relative_path before after)
    set(path "${SOURCE_DIR}/${relative_path}")
    if(NOT EXISTS "${path}")
        message(FATAL_ERROR "EUI compatibility patch target is missing: ${path}")
    endif()
    file(READ "${path}" contents)
    string(FIND "${contents}" "${after}" already_patched)
    if(NOT already_patched EQUAL -1)
        return()
    endif()
    string(FIND "${contents}" "${before}" original_found)
    if(original_found EQUAL -1)
        message(FATAL_ERROR "EUI compatibility patch no longer applies to: ${path}")
    endif()
    string(REPLACE "${before}" "${after}" contents "${contents}")
    file(WRITE "${path}" "${contents}")
endfunction()

zeus_replace_once(
    "core/dsl.h"
    "bool isFocused(const std::string& id) const {\n        return !focusedId_.empty() && focusedId_ == resolveId(id);\n    }"
    "bool isFocused(const std::string& id) const {\n        return !focusedId_.empty() && focusedId_ == resolveId(id);\n    }\n\n    void setFindShortcutTarget(const std::string& id) {\n        findShortcutTargetId_ = resolveId(id);\n    }\n\n    const std::string& findShortcutTargetId() const {\n        return findShortcutTargetId_;\n    }\n\n    void setEscapeShortcut(std::function<bool()> callback) {\n        escapeShortcut_ = std::move(callback);\n    }\n\n    bool invokeEscapeShortcut() const {\n        return escapeShortcut_ ? escapeShortcut_() : false;\n    }\n\n    void setOpenShortcut(std::function<void()> callback) {\n        openShortcut_ = std::move(callback);\n    }\n\n    void invokeOpenShortcut() const {\n        if (openShortcut_) openShortcut_();\n    }\n\n    void setSaveShortcut(std::function<void()> callback) {\n        saveShortcut_ = std::move(callback);\n    }\n\n    void invokeSaveShortcut() const {\n        if (saveShortcut_) saveShortcut_();\n    }")

zeus_replace_once(
    "core/dsl.h"
    "std::string focusedId_;"
    "std::string focusedId_;\n    std::string findShortcutTargetId_;\n    std::function<bool()> escapeShortcut_;\n    std::function<void()> openShortcut_;\n    std::function<void()> saveShortcut_;\n")


zeus_replace_once(
    "core/runtime/runtime_lifecycle.h"
    [=[    if (!keyEvents.empty()) {
        updateKeyInput(keyEvents);
    }]=]
    [=[    keyEvents.erase(std::remove_if(keyEvents.begin(), keyEvents.end(), [&](const KeyEvent& event) {
        if (!event.isDown() || textInputEvent.composing) return false;
        if (event.modifiers.shortcut()) {
            if (event.key == InputKey::F && !ui_.findShortcutTargetId().empty()) {
                setFocusedId(ui_.findShortcutTargetId());
                return true;
            }
            if (event.key == InputKey::O) { ui_.invokeOpenShortcut(); return true; }
            if (event.key == InputKey::S) { ui_.invokeSaveShortcut(); return true; }
        }
        return event.key == InputKey::Escape && ui_.invokeEscapeShortcut();
    }), keyEvents.end());
    if (!keyEvents.empty()) {
        updateKeyInput(keyEvents);
    }]=])
