---
name: add-binding
description: Add a new raylib function, type, or enum binding and update the stub, examples, and docs.
---

# Add binding

## Steps

1. Choose the matching `src/bind_*.cpp` (`bind_math.cpp`, `bind_window.cpp`, `bind_draw.cpp`, `bind_3d.cpp`, `bind_input.cpp`). If adding a new `src/bind_<area>.cpp`, add it to `add_library(asc-raylib SHARED ...)` in `CMakeLists.txt`, declare `void Register<Area>(Registrar& registrar);` in `src/registrar.h`, and call it in `asc_addon_register` in `src/addon.cpp`.

2. Write a generic wrapper (`static void <Name>Generic(asIScriptGeneric* generic)`) using `asIScriptGeneric` accessors (`GetArgDWord`, `GetArgFloat`, `GetArgByte`, `GetArgObject`, `GetObject`) and returns (`SetReturn*`, or placement `new (generic->GetAddressOfReturnLocation()) T(...)`).
   - Pass `Vector2`, `Vector3`, `Color`, and `Camera3D` as `const T &in`.
   - Read `string` arguments as `static_cast<const std::string*>(generic->GetArgObject(i))` and copy any retained text.

3. Register the binding inside `Register<Area>(Registrar& registrar)` using `registrar.Function`, `Method`, `Behaviour`, `ObjectType`, `ObjectProperty`, `Enum`, `EnumValue`, or `Property`. Every callable uses `asCALL_GENERIC` through `Registrar`.

4. Build the addon (`cmake --build build`), then regenerate `raylib.as.predefined`:
   ```sh
   "$ASC_CLI" --no-project --dump-predefined --only-addons --addon build/addon/raylib > raylib.as.predefined.new && mv raylib.as.predefined.new raylib.as.predefined
   ```
   `$ASC_CLI` is the executable passed as `-DASC_CLI=...` at configure time (the build of the pinned CLI), the one `stub-is-current` runs; another `asc` can reject the addon's ABI or engine version. Writing to a temporary file keeps the tracked stub intact if the command fails. Never hand-edit `raylib.as.predefined`.

5. Update `README.md` (API table under `## Use it`) and its Spanish mirror `docs/README.es.md` (table under `## Uso`).

6. Exercise the binding in an existing example under `examples/` or add a new `.as` file (if adding a new file, append its stem to `foreach(example IN ITEMS ...)` in `CMakeLists.txt`).

7. Rebuild and run `ctest --test-dir build --output-on-failure`. Expected: all `check-*` example checks and `stub-is-current` pass with zero compiler warnings.

## Rules

- Keep source formatting consistent with `.clang-format` and `.editorconfig`.
- Never add native calling convention registrations or platform-specific ABI thunks.
