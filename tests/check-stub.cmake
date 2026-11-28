cmake_minimum_required(VERSION 3.21)

# The committed raylib.as.predefined must be what the CLI prints for the built addon.
execute_process(COMMAND "${CLI}" --dump-predefined --only-addons --addon "${ADDON}"
    RESULT_VARIABLE status OUTPUT_VARIABLE dump ERROR_VARIABLE errors ENCODING UTF-8)
if(NOT status EQUAL 0)
    message(FATAL_ERROR "--dump-predefined failed (${status}): ${errors}")
endif()
file(READ "${STUB}" committed)
string(REPLACE "\r\n" "\n" dump "${dump}")
string(REPLACE "\r\n" "\n" committed "${committed}")
if(NOT dump STREQUAL committed)
    file(WRITE "${ADDON}/../raylib.as.predefined.actual" "${dump}")
    message(FATAL_ERROR "raylib.as.predefined is out of date. Regenerate it: angelscript --dump-predefined --only-addons --addon <build>/addon/raylib > raylib.as.predefined")
endif()
