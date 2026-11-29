# Contributing

[中文](./CONTRIBUTING.md) | **English**

We welcome bug reports, feature suggestions, and contributions to SimpleWindow's code, tests, examples, and documentation. You can write issues and pull requests in Chinese or English.

## Open an issue

Search [existing issues](https://github.com/Mzying2001/sw/issues), including closed issues, before choosing a form on the [new issue page](https://github.com/Mzying2001/sw/issues/new/choose).

- **Bug report.** Include the sw version or commit, your Windows and build environment, steps to reproduce, and the expected and actual behavior. Attach a minimal reproduction, logs, or screenshots if available.
- **Feature request.** Explain the problem, your use case, and the behavior you would like to see. Include alternatives or an API sketch if you have them.
- Use a blank issue for other topics. For public API changes or broad changes in behavior, consider opening an issue first to discuss the proposal.

## Develop and verify

On Windows, install Visual Studio with the **Desktop development with C++** workload and a Windows SDK. Make sure `cmake` and `ctest` are available in your terminal. These commands assume CMake uses the Visual Studio generator. Run them from the repository root.

Build the library.

```powershell
cmake -S sw -B build
cmake --build build --config Release
```

Build and run the relevant examples when changing an example or UI behavior.

```powershell
cmake -S examples -B examples/build
cmake --build examples/build --config Release
```

For example, launch Hello World by running `.\examples\build\01_helloworld\Release\01_helloworld.exe`.

Run unit tests with the same Release configuration as [Windows CI](./.github/workflows/unit-tests.yml).

```powershell
cmake -S tests -B tests/build
cmake --build tests/build --config Release
ctest --test-dir tests/build -C Release --output-on-failure
```

## Code and commit conventions

- Keep code compatible with C++14 and encode source files as UTF-8. Follow the applicable `.clang-format` and `.editorconfig` files. Use PascalCase for classes, methods, properties, and enums, `_camelCase` for private fields, and Chinese for Doxygen comments.
- Add focused tests in [`tests/unit/`](./tests/unit/) when behavior changes call for coverage. For control, layout, or input changes, you can also verify the behavior manually in a relevant example.
- GitHub Actions generates [`docs/`](./docs/) and [`single_header/`](./single_header/). Make changes in the source files or Doxygen comments, such as those in [`sw/inc/`](./sw/inc/) and [`sw/src/`](./sw/src/).
- Use Conventional Commits with a concise Chinese summary, for example `fix(layout): 修复隐藏子控件的测量行为`. The scope is optional. For non-trivial changes, explain why and how in the commit body. Commit code and test changes separately.

## Open a pull request

1. Fork the project on GitHub and clone your fork. Add the original repository as `upstream` and create a working branch from the latest `upstream/dev`.

   ```powershell
   git remote add upstream https://github.com/Mzying2001/sw.git
   git fetch upstream
   git switch -c my-change upstream/dev
   ```

2. After making and verifying your changes, commit them and push your working branch to your fork.
3. Open a pull request on GitHub with `Mzying2001/sw` as the base repository. Use `dev` as the base branch for most contributions. In the template, describe the change and its rationale, the verification steps and results, and any compatibility impact. Reference related issues by number, such as `#123`.
