# App state updates can change paint/clip bounds without changing the tree.
# Rebuild the retained cache after every compose, not on idle render frames.
if(NOT DEFINED SOURCE_DIR OR NOT IS_DIRECTORY "${SOURCE_DIR}")
    message(FATAL_ERROR "SOURCE_DIR must point to an EUI-NEO checkout")
endif()
set(path "${SOURCE_DIR}/core/runtime/runtime_lifecycle.h")
file(READ "${path}" contents)
set(before [=[    fullTreeUpdateRequested_ = true;
    logicalWidth_ = logicalWidth;]=])
set(after [=[    // Zeus: clear retained pixels after all state-driven compositions.
    requestFullPaint();
    fullTreeUpdateRequested_ = true;
    logicalWidth_ = logicalWidth;]=])
string(FIND "${contents}" "${after}" already_patched)
if(NOT already_patched EQUAL -1)
    return()
endif()
string(FIND "${contents}" "${before}" original_found)
if(original_found EQUAL -1)
    message(FATAL_ERROR "EUI compose repaint patch no longer applies to: ${path}")
endif()
string(REPLACE "${before}" "${after}" contents "${contents}")
file(WRITE "${path}" "${contents}")
