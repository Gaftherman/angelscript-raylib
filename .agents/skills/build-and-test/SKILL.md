---
name: build-and-test
description: Configure, compile the raylib addon, and run the example and stub tests.
---

# Build and test

## Prerequisites

- Submodules initialized (`external/raylib/CMakeLists.txt` and `external/angelscript-cli/include/angelscript-cli/addon.h` exist).
- CMake >= 3.22, Ninja, a C++20 compiler (MSVC on Windows; on Linux, X11/OpenGL dev packages).
- On Windows, run from an MSVC developer environment (matching CI's `ilammy/msvc-dev-cmd`).

## Steps

1. Verify submodule pins:
   ```sh
   python scripts/check-submodule-pins.py
   ```
   Expected: `ok` for `external/raylib` and `external/angelscript-cli`, exit code `0`.

2. Optional: if you do not already have an `angelscript` / `asc` binary for `ASC_CLI`, build the pinned CLI from `external/angelscript-cli/`:
   ```sh
   cmake --preset <preset>
   cmake --build --preset <preset> --config Release
   ```
   Presets in `external/angelscript-cli/CMakePresets.json` include `windows-x64`, `linux-x64`, and `macos`; this produces `external/angelscript-cli/build/<preset>/bin/angelscript` (`.exe` on Windows).

3. Configure the addon (omit `-DASC_CLI=...` to build without registering CTest targets):
   ```sh
   cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DASC_CLI=/path/to/angelscript
   ```

4. Build:
   ```sh
   cmake --build build
   ```
   Expected: `build/addon/raylib/` contains the shared library (`raylib.dll`, `libraylib.so` or `libraylib.dylib`), `addon.json`, and `raylib.as.predefined`.

5. Run tests (requires `ASC_CLI` set at configure time):
   ```sh
   ctest --test-dir build --output-on-failure
   ```
   Expected: `check-hello`, `check-charges`, `check-rotate2d`, `check-rotate3d`, `check-bench`, and `stub-is-current` all pass.

## Rules

- Never edit files inside `external/`.
- Use `-DASCLI_DIR=/path/to/angelscript-cli` (or env `ASCLI_DIR`) only when testing against another CLI checkout; keep `external/angelscript-cli` pinned for releases.
