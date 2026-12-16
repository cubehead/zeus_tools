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


# Input callbacks layered on the v0.6.7 KeyEvent/TextInputEvent API.
# A composing IME owns Return: it can commit either a candidate or literal
# preedit text. Do not also insert a newline or submit a single-line field.
zeus_replace_once("components/input.h"
[=[if (!state.compositionText.empty() &&
                            (event.key == core::InputKey::Backspace ||]=]
[=[if (!state.compositionText.empty() &&
                            (event.key == core::InputKey::Enter ||
                             event.key == core::InputKey::Backspace ||]=])

zeus_replace_once("components/input.h"
[=[    std::function<void(bool)> onFocus_;]=]
[=[    std::function<void(bool)> onFocus_;
    std::function<void(int, int)> onSelectionStart_;
    std::function<void(int, int)> onSelectionChange_;
    std::function<void(int, int)> onSelectionEnd_;
    std::function<void()> onCopy_;
    std::function<void()> onSelectAll_;
    std::function<bool(bool)> onHistory_;]=])

zeus_replace_once("components/input.h"
[=[    InputBuilder& onFocus(std::function<void(bool)> callback) {
        onFocus_ = std::move(callback);
        return *this;
    }]=]
[=[    InputBuilder& onFocus(std::function<void(bool)> callback) {
        onFocus_ = std::move(callback);
        return *this;
    }
    InputBuilder& onSelectionStart(std::function<void(int, int)> callback) {
        onSelectionStart_ = std::move(callback);
        return *this;
    }
    InputBuilder& onSelectionChange(std::function<void(int, int)> callback) {
        onSelectionChange_ = std::move(callback);
        return *this;
    }
    InputBuilder& onSelectionEnd(std::function<void(int, int)> callback) {
        onSelectionEnd_ = std::move(callback);
        return *this;
    }
    InputBuilder& onCopy(std::function<void()> callback) {
        onCopy_ = std::move(callback);
        return *this;
    }
    InputBuilder& onSelectAll(std::function<void()> callback) {
        onSelectAll_ = std::move(callback);
        return *this;
    }
    InputBuilder& onHistory(std::function<bool(bool)> callback) {
        onHistory_ = std::move(callback);
        return *this;
    }]=])

zeus_replace_once("components/input.h"
[=[        const std::function<void(bool)> onFocus = onFocus_;]=]
[=[        const std::function<void(bool)> onFocus = onFocus_;
        const auto onSelectionStart = onSelectionStart_;
        const auto onSelectionChange = onSelectionChange_;
        const auto onSelectionEnd = onSelectionEnd_;
        const auto onCopy = onCopy_;
        const auto onSelectAll = onSelectAll_;
        const auto onHistory = onHistory_;]=])

zeus_replace_once("components/input.h"
[=[.onPress([&state, controlWidth, inset, layout, documentIndex]]=]
[=[.onPress([&state, controlWidth, inset, layout, documentIndex, onSelectionStart, onSelectionChange]]=])

zeus_replace_once("components/input.h"
[=[                        state.selecting = true;
                    })]=]
[=[                        state.selecting = true;
                        if (onSelectionStart) onSelectionStart(state.selectionStart, state.selectionEnd);
                        if (onSelectionChange) onSelectionChange(state.selectionStart, state.selectionEnd);
                    })
                    .onRelease([&state, onSelectionEnd](const core::PointerEvent&, const core::Rect&) {
                        state.selecting = false;
                        if (onSelectionEnd) onSelectionEnd(state.selectionStart, state.selectionEnd);
                    })]=])

zeus_replace_once("components/input.h"
[=[.onDrag([&state, width, controlWidth, inset, fontSize, fontFamily, allowMultiline, textHeight, layout, documentIndex]]=]
[=[.onDrag([&state, width, controlWidth, inset, fontSize, fontFamily, allowMultiline, textHeight, layout, documentIndex, onSelectionChange]]=])

zeus_replace_once("components/input.h"
[=[                        state.selectionEnd = state.cursor;
                        if (allowMultiline)]=]
[=[                        state.selectionEnd = state.cursor;
                        if (onSelectionChange) onSelectionChange(state.selectionStart, state.selectionEnd);
                        if (allowMultiline)]=])

zeus_replace_once("components/input.h"
[=[hit.onKeyEvent([&state, allowMultiline, password, onChange, onEnter, width, inset, fontSize, fontFamily, textHeight]]=]
[=[hit.onKeyEvent([&state, allowMultiline, password, onChange, onEnter, width, inset, fontSize, fontFamily, textHeight, onSelectionChange, onCopy, onSelectAll, onHistory]]=])

zeus_replace_once("components/input.h"
[=[                        if (undo || redo) {]=]
[=[                        if ((undo || redo) && onHistory && onHistory(redo)) return true;
                        if (undo || redo) {]=])

zeus_replace_once("components/input.h"
[=[                            return true;
                        }

                        if (shortcut]=]
[=[                            if (onSelectionChange) onSelectionChange(state.selectionStart, state.selectionEnd);
                            return true;
                        }

                        if (shortcut]=])

zeus_replace_once("components/input.h"
[=[                            state.cursor = state.selectionEnd;
                        } else if (shortcut]=]
[=[                            state.cursor = state.selectionEnd;
                            if (onSelectAll) onSelectAll();
                        } else if (shortcut]=])

zeus_replace_once("components/input.h"
[=[InputModel::copySelection(state);]=]
[=[{ if (onCopy) onCopy(); else InputModel::copySelection(state); }]=])

zeus_replace_once("components/input.h"
[=[                        return handled;]=]
[=[                        if (onSelectionChange) onSelectionChange(state.selectionStart, state.selectionEnd);
                        return handled;]=])

zeus_replace_once("components/input.h"
[=[.onTextInput([&state, allowMultiline, onChange, width, inset, fontSize, fontFamily]]=]
[=[.onTextInput([&state, allowMultiline, onChange, width, inset, fontSize, fontFamily, onSelectionChange]]=])

zeus_replace_once("components/input.h"
[=[                        insertText(event.pasteText);]=]
[=[                        insertText(event.pasteText);
                        if (onSelectionChange) onSelectionChange(state.selectionStart, state.selectionEnd);]=])
