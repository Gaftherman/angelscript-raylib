---
name: release
description: Prepare a version bump, changelog entry, and release checks before tagging a release.
---

# Release

## Steps

1. Verify the submodule pins:
   ```sh
   python scripts/check-submodule-pins.py
   ```
   Expected: exit code `0`. The build and tests run in step 3, after the version is set.

2. Set the new `<x.y.z>` version in `CMakeLists.txt`:
   `project(angelscript-raylib VERSION <x.y.z> LANGUAGES C CXX)`
   (CI in `.github/workflows/release.yml` fails if tag `v<x.y.z>` does not match `CMakeLists.txt`.)

3. Run the `build-and-test` skill with the pinned CLI (`-DASC_CLI=...`). Expected: all six tests pass: `check-hello`, `check-charges`, `check-rotate2d`, `check-rotate3d`, `check-bench` and `stub-is-current`. A build configured without the CLI registers no tests.

4. Update `CHANGELOG.md` following Keep a Changelog:
   - Move items from `## [Unreleased]` to `## [<x.y.z>] - YYYY-MM-DD`.
   - Update the `**Full Changelog**:` link at the bottom.

5. Check that release notes extract cleanly:
   ```sh
   python -I scripts/extract-release-notes.py --tag v<x.y.z>
   ```
   Expected: prints the `## [<x.y.z>]` section and exits `0`.

6. Hand off to the user to commit and push the `v<x.y.z>` tag. On tag push, `.github/workflows/release.yml` builds Windows x64, Linux x64, and macOS arm64, runs `ctest`, packages `angelscript-raylib-as<angelscript-version>-<system>-<arch>.tar.gz` (containing `raylib/` plus `LICENSE` and `THIRD_PARTY_NOTICES.md`) with its `.sha256`, and creates the GitHub release.

## Rules

- Never run `git add`, `git commit`, `git tag`, or `git push`; only the user commits, tags, and pushes.
- Keep `CMakeLists.txt` `VERSION` and `CHANGELOG.md` section header matching `v<x.y.z>`.
