---
name: bump-dependency
description: Bump external/raylib or external/angelscript-cli to a newer stable release tag.
---

# Bump dependency

## Steps

1. Check current pins and list newer stable remote tags:
   ```sh
   python scripts/check-submodule-pins.py --report
   ```
   Expected: prints `ok` for each submodule and notes any newer stable tag.

2. Pick a stable release tag (never `-rc`, `-beta`, `-alpha`, `-dev`, `-pre`, or `-snapshot`). Inside the target submodule (`external/raylib` or `external/angelscript-cli`), fetch tags and check out that tag:
   ```sh
   git -C external/<name> fetch --tags
   git -C external/<name> checkout <tag>
   ```
   If bumping `external/angelscript-cli`, check whether its nested submodules need `git submodule update --init --recursive` inside `external/angelscript-cli`.

3. Update the matching `tag = <tag>` line in `.gitmodules` to the exact tag checked out in step 2.

4. Verify the gate passes:
   ```sh
   python scripts/check-submodule-pins.py
   ```
   Expected: `ok   external/<name>: <tag>` and exit code `0`.

5. If `external/raylib` version changed, update any version mentions in `addon.json.in`, `README.md`, `docs/README.es.md`, and `CHANGELOG.md`.

6. After a CLI bump, rebuild the pinned CLI first (its build is what `-DASC_CLI=...` points to). Then configure with `-DASC_CLI=...`, build, and run `ctest --test-dir build --output-on-failure`. If `stub-is-current` fails after an AngelScript/CLI bump, regenerate `raylib.as.predefined` as in the `add-binding` skill (step 4), with the same `$ASC_CLI`.

7. Let the user review and commit the submodule gitlink, `.gitmodules`, and any doc or stub updates together.

## Rules

- Never run `git submodule update --remote`.
- Never edit files inside `external/`.
- Only the user commits or pushes.
