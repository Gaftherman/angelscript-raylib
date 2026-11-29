# Contributing to AngelScript raylib

**[English](CONTRIBUTING.md)** | **[Español](docs/CONTRIBUTING.es.md)**

Thank you for helping. Bug reports, fixes, new bindings, documentation and examples are all welcome.

## Report a problem

Open an [issue](https://github.com/Gaftherman/angelscript-raylib/issues) with the output of `asc --version`, your operating system, the steps to reproduce it and the output you saw. A script of a few lines that reproduces the problem helps most.

## Propose a change

1. Fork the repository and create a branch from `main`.
2. Keep each change small and focused, with tests when behaviour changes.
3. Write commit messages as `type(scope): short imperative description` without a trailing period. Types: `feat`, `fix`, `test`, `perf`, `refactor`, `style`, `docs`, `chore`.
4. Open a pull request that says what changed and how you checked it.

## Build and test

See [Building from source](README.md#building-from-source). `ctest` compiles the five examples with the addon and checks that `raylib.as.predefined` matches the API the CLI prints. After you change a binding, regenerate the stub:

~~~sh
asc --no-project --dump-predefined --only-addons --addon build/addon/raylib > raylib.as.predefined
~~~

Every submodule is pinned by its gitlink to the commit of a stable release tag, never to a development branch, and `.gitmodules` records it under `tag =`. `python scripts/check-submodule-pins.py --report` checks that the gitlink, `tag`, and remote tag match (CI runs it) and lists newer releases. To update one, check out the new stable tag inside the submodule, update `tag =` in `.gitmodules`, and commit both together; never run `git submodule update --remote`. Stage the moved submodule and `.gitmodules` (`git add`) before running the gate: it compares the tag with the recorded gitlink and fails when the checkout differs.

## Bind more of raylib

- Add the function to the matching `src/bind_*.cpp` as a generic wrapper (`void Name(asIScriptGeneric*)`) and register it in that file's `Register…` function. The generic convention keeps the addon independent of the platform's native calling convention.
- Take vectors and colors as `const Vector2 &in` and `const Color &in`; read them with `GetArgObject`. Return value types with placement new on `GetAddressOfReturnLocation()`.
- Read a `string` argument as `const std::string*` from `GetArgObject` and copy what you keep: the addon and the CLI have separate heaps on Windows.
- Add the function to the table in `README.md` and `docs/README.es.md`, and use it in an example when that helps.
- Read [docs/ADDONS.md of the CLI](https://github.com/angelscript-tools/angelscript-cli/blob/main/docs/ADDONS.md) for the rules of the contract.

## Style

C++20. Follow `.editorconfig` (4 spaces, LF). Warnings are errors (`/W4 /WX` on MSVC, `-Wall -Wextra -Wpedantic -Werror` elsewhere).

## License

By contributing you agree that your work is released under the [MIT License](LICENSE).

## Related projects

| Project | Use |
| --- | --- |
| [angelscript-cli](https://github.com/angelscript-tools/angelscript-cli) | Runs the scripts and loads the addon |
| [angelscript-lsp](https://github.com/angelscript-tools/angelscript-lsp) | Editor support for VS Code |
