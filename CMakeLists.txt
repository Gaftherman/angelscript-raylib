cmake_minimum_required(VERSION 3.21)

# angelscript-cli links the C runtime statically on Windows, so the addon does too: both sides then agree on the layout of
# the standard library types that cross the boundary (see docs/ADDONS.md in angelscript-cli).
if(NOT DEFINED CMAKE_MSVC_RUNTIME_LIBRARY)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

project(angelscript-raylib VERSION 0.1.0 LANGUAGES C CXX)

# The CLI checkout provides addon.h and the angelscript.h of the release it runs. Point ASCLI_DIR at another checkout to
# try an addon against an unreleased CLI.
# `asc addon install --build` configures without options, so the environment variable ASCLI_DIR can stand in for -DASCLI_DIR.
if(DEFINED ENV{ASCLI_DIR} AND NOT "$ENV{ASCLI_DIR}" STREQUAL "")
    set(ascli_default "$ENV{ASCLI_DIR}")
else()
    set(ascli_default "${CMAKE_CURRENT_SOURCE_DIR}/external/angelscript-cli")
endif()
set(ASCLI_DIR "${ascli_default}" CACHE PATH "Checkout of angelscript-cli")
set(ASCLI_SDK "${ASCLI_DIR}/external/angelscript/sdk" CACHE PATH "AngelScript SDK of that checkout")
# The angelscript executable the tests run. Leave empty to skip them.
set(ASC_CLI "" CACHE FILEPATH "angelscript-cli executable used by the tests")

if(NOT EXISTS "${ASCLI_DIR}/include/angelscript-cli/addon.h" OR NOT EXISTS "${ASCLI_SDK}/angelscript/include/angelscript.h")
    message(FATAL_ERROR "angelscript-cli not found in ${ASCLI_DIR}. Run: git submodule update --init --recursive external/angelscript-cli")
endif()
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/raylib/CMakeLists.txt")
    message(FATAL_ERROR "raylib not found. Run: git submodule update --init external/raylib")
endif()

# The AngelScript release the addon is built for goes into addon.json, where `asc addon` reads it.
file(STRINGS "${ASCLI_SDK}/angelscript/include/angelscript.h" ASC_ANGELSCRIPT_VERSION_LINE
    REGEX "^#define ANGELSCRIPT_VERSION_STRING")
string(REGEX REPLACE ".*\"([^\"]+)\".*" "\\1" ASC_ANGELSCRIPT_VERSION "${ASC_ANGELSCRIPT_VERSION_LINE}")
string(REGEX REPLACE " .*" "" ASC_ANGELSCRIPT_VERSION "${ASC_ANGELSCRIPT_VERSION}")

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
add_subdirectory(external/raylib EXCLUDE_FROM_ALL)

add_library(asc-raylib SHARED
    src/addon.cpp
    src/bind_math.cpp
    src/bind_window.cpp
    src/bind_draw.cpp
    src/bind_3d.cpp
    src/bind_input.cpp
)
target_compile_features(asc-raylib PRIVATE cxx_std_20)
set_target_properties(asc-raylib PROPERTIES CXX_EXTENSIONS OFF)
target_include_directories(asc-raylib PRIVATE src "${ASCLI_DIR}/include")
target_include_directories(asc-raylib SYSTEM PRIVATE "${ASCLI_SDK}/angelscript/include")
target_link_libraries(asc-raylib PRIVATE raylib)
target_compile_definitions(asc-raylib PRIVATE ASC_RAYLIB_VERSION="${PROJECT_VERSION}")
if(MSVC)
    target_compile_options(asc-raylib PRIVATE /W4 /WX)
else()
    target_compile_options(asc-raylib PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

# build/addon/raylib/ is the folder `angelscript --addon` takes: the library, addon.json and the stub.
set(ASC_ADDON_DIR "$<1:${CMAKE_BINARY_DIR}/addon/raylib>")
set_target_properties(asc-raylib PROPERTIES
    OUTPUT_NAME raylib
    RUNTIME_OUTPUT_DIRECTORY "${ASC_ADDON_DIR}"
    LIBRARY_OUTPUT_DIRECTORY "${ASC_ADDON_DIR}"
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/import")
if(APPLE)
    set_target_properties(asc-raylib PROPERTIES SUFFIX ".dylib")
endif()
configure_file(addon.json.in "${CMAKE_BINARY_DIR}/addon.json" @ONLY)
# A target of its own, so the manifest and the stub are copied on every build, not only when the library relinks.
add_custom_target(asc-raylib-files ALL
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_BINARY_DIR}/addon.json" "${CMAKE_CURRENT_SOURCE_DIR}/raylib.as.predefined" "${ASC_ADDON_DIR}"
    DEPENDS asc-raylib)

include(CTest)
if(BUILD_TESTING AND ASC_CLI)
    foreach(example IN ITEMS hello charges rotate2d rotate3d bench)
        add_test(NAME check-${example}
            COMMAND "${ASC_CLI}" --addon "${CMAKE_BINARY_DIR}/addon/raylib" --check "${CMAKE_CURRENT_SOURCE_DIR}/examples/${example}.as")
    endforeach()
    add_test(NAME stub-is-current
        COMMAND "${CMAKE_COMMAND}" "-DCLI=${ASC_CLI}" "-DADDON=${CMAKE_BINARY_DIR}/addon/raylib"
                "-DSTUB=${CMAKE_CURRENT_SOURCE_DIR}/raylib.as.predefined" -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/check-stub.cmake")
endif()
