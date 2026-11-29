# AngelScript raylib

**[English](README.md)** | **[Español](docs/README.es.md)**

[raylib](https://github.com/raysan5/raylib) for AngelScript: open a window, draw 2D and 3D shapes and text, and read the keyboard and mouse from a script that [angelscript-cli](https://github.com/angelscript-tools/angelscript-cli) runs. It is the first addon of the CLI, and a template for writing your own.

```sh
asc --addon raylib examples/charges.as
```

The example shows an electron moving in the electric field of two charges you can drag and in a magnetic field you change with the arrow keys: `F = q (E + v × B)`.

## Install

Install [angelscript-cli](https://github.com/angelscript-tools/angelscript-cli/releases/latest) 1.4.0 or later, then:

```sh
asc addon install Gaftherman/angelscript-raylib
asc addon show raylib
```

That downloads the release built for your AngelScript version and system and installs it in `~/.angelscript/addons/raylib/` (see where with `asc addon show`). If the release has no build for your system, compile it here with `asc addon install --build Gaftherman/angelscript-raylib` (git, cmake and a C++20 compiler needed). Use `asc addon install Gaftherman/angelscript-raylib@v0.1.0` for a given version.

A script uses it with `asc --addon raylib script.as`, or with no flag at all when an `as.json` next to the script lists it:

```json
{ "addons": ["raylib"] }
```

The CLI refuses an addon built for another AngelScript version and says so; `asc --version` shows yours.

## Use it

```angelscript
void main()
{
    InitWindow(800, 450, "My window");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawCircleV(GetMousePosition(), 40, RED);
        EndDrawing();
    }

    CloseWindow();
}
```

The script owns the loop, so there are no callbacks. Names and arguments follow raylib; the pieces that differ are:

| Area | Bound |
| --- | --- |
| Math | `Vector2` (`x`, `y`) with `+ - * /`, unary `-`, `+= -= *= /=`, `==`, and the methods `length()`, `lengthSquared()`, `normalized()`, `dot(v)`, `cross(v)` (`x*v.y - y*v.x`), `perpendicular()` (`(-y, x)`), `distanceTo(v)`, `rotate(radians)` (counter-clockwise, as in a math textbook; the screen's y axis points down), `lerp(v, t)`. Also `Clamp` and `Lerp` for floats |
| 3D math | `Vector3()` and `Vector3(x, y, z)` with float fields `x`, `y`, `z`, the operators `+ - * /` (scalar multiplication and division), unary `-`, `+= -= *= /=`, `==`, and the methods `length()`, `lengthSquared()`, `normalized()`, `dot(v)`, `cross(v)`, `distanceTo(v)`, `rotateY(radians)` (right-handed), and `lerp(v, t)` |
| Math constants | `PI`, `DEG2RAD`, and `RAD2DEG` are read-only floats |
| Color | `Color(r, g, b, a = 255)` with `r g b a`, `Fade(color, alpha)` and `ColorAlpha` (alpha from 0 to 1), and the 26 raylib colors (`RED`, `RAYWHITE`, …) |
| Window | `InitWindow`, `CloseWindow`, `WindowShouldClose`, `IsWindowReady`, `SetTargetFPS`, `GetFrameTime`, `GetTime`, `GetFPS`, `GetScreenWidth`, `GetScreenHeight`, `SetWindowTitle`, `TakeScreenshot`, `SetConfigFlags` with the `ConfigFlags` values `FLAG_VSYNC_HINT`, `FLAG_MSAA_4X_HINT`, `FLAG_WINDOW_RESIZABLE`, and `GetRandomValue(min, max)`, `SetRandomSeed` |
| Drawing | `BeginDrawing`, `EndDrawing`, and `ClearBackground`. Pass `Vector2` points to `DrawLineV`, `DrawLineEx`, `DrawCircleV`, `DrawCircleLinesV`, `DrawRectangleV`, `DrawTriangle`, and `DrawTriangleLines` (triangle vertices go counter-clockwise on screen). `DrawCircle`, `DrawCircleLines`, `DrawLine`, `DrawRectangle`, and `DrawRectangleLines` use integer coordinates. For text, use `DrawText` (integer position), `MeasureText`, and `DrawFPS` |
| 2D rotation | In `DrawRectanglePro(x, y, width, height, origin, rotationDegrees, color)`, the float coordinates `x` and `y` place the pivot, and `origin` gives its `Vector2` offset from the top-left corner of the rectangle. `DrawPoly(center, sides, radius, rotationDegrees, color)` and `DrawPolyLines` use a `Vector2` center |
| 3D camera | `Camera3D()` and `Camera3D(position, target, fovy)` start with `up = Vector3(0, 1, 0)` and perspective projection. The writable fields are `position`, `target`, `up` (all `Vector3`), `fovy` (`float`), and `projection` (`int`, 0 for perspective, 1 for orthographic). `fovy` is the vertical field of view in degrees for perspective and the vertical view size for orthographic. Use `BeginMode3D(camera)` and `EndMode3D()` within the drawing loop |
| 3D drawing | `DrawCube(position, width, height, length, color)` and `DrawCubeWires`, `DrawSphere(position, radius, color)`, `DrawSphereWires(position, radius, rings, slices, color)`, `DrawCylinder(position, radiusTop, radiusBottom, height, slices, color)` and `DrawCylinderWires`, `DrawLine3D(start, end, color)`, `DrawGrid(slices, spacing)`, `DrawTriangle3D(v1, v2, v3, color)` (counter-clockwise), `DrawPlane(center, size, color)` (XZ plane with a `Vector2` size) |
| Transforms | `PushMatrix()` saves the current transform. Apply `Translate(x, y, z)`, `Rotate(degrees, x, y, z)` around axis `(x, y, z)`, or `Scale(x, y, z)`, then restore the transform with `PopMatrix()` |
| Input | `IsKeyDown`, `IsKeyPressed`, `IsKeyReleased`, `IsMouseButtonDown`, `IsMouseButtonPressed`, `IsMouseButtonReleased`, `GetMousePosition`, `GetMouseWheelMove`, and the enums `Key` (letters, digits, `F1`–`F12`, arrows, `KEY_SPACE`, `KEY_ENTER`, `KEY_ESCAPE`, shift, control, alt, and a few more) and `MouseButton` |

Vectors and colors you pass in go by reference (`const Vector2 &in`), never by value; the ones a function returns (`GetMousePosition()`, `Fade`, `normalized()`) are values. `raylib.as.predefined` describes all of it, so [AngelLSP](https://github.com/angelscript-tools/angelscript-lsp) completes and checks your scripts. It holds only the raylib API, so keep it next to the CLI's `angelscript-cli.as.predefined` and set `"angelscript.predefined.active": "all"` so the language server loads both (the repository's `.vscode/settings.json` does it). Regenerate it with `asc --no-project --dump-predefined --only-addons --addon raylib > raylib.as.predefined`.

## Examples

| Script | Shows |
| --- | --- |
| [`hello.as`](examples/hello.as) | A window and a circle that follows the mouse |
| [`charges.as`](examples/charges.as) | The field of two charges, an electron under `F = q (E + v × B)`, and dragging with the mouse |
| [`rotate2d.as`](examples/rotate2d.as) | A rotating square, triangle, and circle marker |
| [`rotate3d.as`](examples/rotate3d.as) | A rotating cube, wire-covered sphere, and triangle above a grid |
| [`bench.as`](examples/bench.as) | 2,000 animated shapes plus a script-side math load for 600 frames, with its timings printed |

### Screenshots

Two moments of each demo, 35 frames apart (`TakeScreenshot` writes them):

| 2D: square, triangle, circle | 3D: cube, sphere, triangle |
| --- | --- |
| ![rotate2d at frame 100](docs/images/rotate2d-a.png) | ![rotate3d at frame 100](docs/images/rotate3d-a.png) |
| ![rotate2d at frame 135](docs/images/rotate2d-b.png) | ![rotate3d at frame 135](docs/images/rotate3d-b.png) |

### JIT

`examples/bench.as` times 14,400 script-side pair interactions per frame (120 x 120, trig and division) apart from drawing. On Windows x64 with the JIT build of the CLI (`angelsea`), averaged over 600 frames, uncapped: the script part drops from 1.12 ms to 0.21 ms (5.4x) and a whole frame, 2,000 shapes included, from 2.99 ms to 1.85 ms. Drawing stays in raylib, so the JIT speeds up your code and not the draw calls. Run it with `--no-jit` to compare.


## Building from source

```sh
git clone --recurse-submodules https://github.com/Gaftherman/angelscript-raylib.git
cd angelscript-raylib
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DASC_CLI=/path/to/angelscript
cmake --build build
ctest --test-dir build
```

The result is `build/addon/raylib/`, the folder `asc --addon build/addon/raylib` takes. The `as.json` at the root of the repository points to it, so `asc examples/charges.as` and F5 in VS Code run the examples after a build; a project that installed the addon lists `"raylib"` instead. A C++20 compiler of the same family as the CLI is needed (MSVC on Windows). On Linux install `libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libgl1-mesa-dev`.

The submodules are `external/raylib` and `external/angelscript-cli` (for `addon.h` and the AngelScript header). Every submodule is pinned by its gitlink to the commit of a stable release tag, and its `tag =` entry in `.gitmodules` names that tag. `python scripts/check-submodule-pins.py` verifies they match the remote stable release (and `--report` lists newer releases); CI enforces it. Never run `git submodule update --remote`; to update a submodule, check out the new stable tag inside it, update `tag =` in `.gitmodules`, and commit both together. Stage the moved submodule and `.gitmodules` (`git add`) before running the gate: it compares the tag with the recorded gitlink and fails when the checkout differs.

## Documentation

- [Addons in angelscript-cli](https://github.com/angelscript-tools/angelscript-cli/blob/main/docs/ADDONS.md) — the contract this addon implements.
- [CHANGELOG.md](CHANGELOG.md) — release history.
- [CONTRIBUTING.md](CONTRIBUTING.md) — how to help, and how to bind more of raylib.

## Roadmap

- Textures, fonts and sound.
- `Rectangle`, `Camera2D` and collision helpers.
- `asc addon install Gaftherman/angelscript-raylib` works today; the CLI package manager will fold it into `install`, with the addons listed in `as.json`.

## Support

Open an [issue](https://github.com/Gaftherman/angelscript-raylib/issues) with the output of `asc --version`, your operating system and a short script that reproduces the problem. Problems with loading addons in general go to [angelscript-cli](https://github.com/angelscript-tools/angelscript-cli/issues).

## Related

| Project | Use |
| --- | --- |
| [angelscript-cli](https://github.com/angelscript-tools/angelscript-cli) | Runs the scripts and loads the addon |
| [angelscript-lsp](https://github.com/angelscript-tools/angelscript-lsp) | Editor support for VS Code |
| [angelscript-jit](https://github.com/angelscript-tools/angelscript-jit) | Optional JIT compiler of the CLI |

## Credits

| Project | License | Use |
| --- | --- | --- |
| [raylib](https://github.com/raysan5/raylib) by Ramon Santamaria | zlib | The graphics library |
| [AngelScript](https://github.com/anjo76/angelscript) by Andreas Jönsson | zlib | The language; only its header is used |

Their licenses are reproduced in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) and ship with every release.

## License

This repository is licensed under the [MIT License](LICENSE).
