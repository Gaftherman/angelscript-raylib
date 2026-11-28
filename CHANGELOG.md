# Changelog

All notable changes to this project are documented in this file. The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

## [Unreleased]

## [0.1.0] - 2026-11-28

### Added

- The first addon for [angelscript-cli](https://github.com/angelscript-tools/angelscript-cli) (1.4.0 or later), built on raylib 6.2: `Vector2` with its operators, `Color` and the 26 raylib colors, window and timing functions, random values, 2D drawing (with `Vector2` and with integer coordinates) and text, keyboard and mouse input, `Clamp` and `Lerp`, and the `Key`, `MouseButton` and `ConfigFlags` enums. Every function uses the generic calling convention, so it needs no per-platform native calling code.
- `Vector3`, `Camera3D`, 3D drawing (`DrawCube`, `DrawSphere`, `DrawCylinder`, `DrawGrid`, `DrawTriangle3D`, and the wire versions), the matrix stack (`PushMatrix`, `Rotate`, `Translate`, `Scale`), more 2D shapes (`DrawTriangle`, `DrawRectanglePro`, `DrawPoly`), `DEG2RAD`, `RAD2DEG`, `PI` and `TakeScreenshot`.
- The examples `rotate2d.as` and `rotate3d.as` (a rotating square, triangle and circle in 2D; a cube, sphere and triangle in 3D, with screenshots in the README) and `bench.as` (a JIT comparison: 5.4x faster script math on the `angelsea` build).
- `raylib.as.predefined`, the stub that AngelLSP reads, checked against the built addon by a test.
- The examples `hello.as`, `charges.as` (an electron in the field of two draggable charges and a magnetic field), `rotate2d.as`, `rotate3d.as`, and `bench.as` (2,000 animated shapes over 600 frames). The rotation examples use added 2D drawing functions, angle constants, `Vector3`, `Camera3D`, 3D drawing functions, and transform helpers.
- `asc addon install Gaftherman/angelscript-raylib` installs it: the release workflow publishes `angelscript-raylib-as<AngelScript version>-<system>-<arch>.tar.gz` and its `.sha256` for Windows x64, Linux x64 and macOS arm64, and `addon.json` states the addon's ABI and the AngelScript release it was built for. `--build` compiles it from source instead.
- A ready-to-open workspace: an `as.json` that loads the build (so `asc examples/charges.as` and F5 work with no flag), `angelscript.rules.json`, `.vscode/launch.json`, and both stubs, `raylib.as.predefined` (only the raylib API) and `examples/angelscript-cli.as.predefined`.
- CI on Windows x64, Linux x64 and macOS arm64, and `scripts/check-submodule-pins.py`, which fails when a submodule is not on a stable release tag.

**Full Changelog**: https://github.com/Gaftherman/angelscript-raylib/commits/v0.1.0
