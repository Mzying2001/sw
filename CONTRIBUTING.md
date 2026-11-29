# 贡献指南

**中文** | [English](./CONTRIBUTING.en.md)

欢迎为 SimpleWindow 报告问题、提出建议，或贡献代码、测试、示例和文档。Issue 和 PR 均可使用中文或英文。

## 提交 Issue

先搜索 [已有 Issue](https://github.com/Mzying2001/sw/issues)，包括已关闭的 Issue，再从 [新建 Issue 页面](https://github.com/Mzying2001/sw/issues/new/choose) 选择合适的表单。

- **Bug 报告**。提供 sw 版本或提交、Windows 和构建环境、复现步骤、预期行为及实际行为。如有最小复现代码、日志或截图，请一并附上。
- **功能建议**。说明想解决的问题、实际使用场景和期望行为。如有备选方案或 API 草案，也可以一并提供。
- 其他主题可以使用空白 Issue。涉及公开 API 或大范围行为变更时，建议先开 Issue 讨论。

## 开发与验证

在 Windows 上安装 Visual Studio，选择“使用 C++ 的桌面开发”工作负载并包含 Windows SDK。确保终端可以运行 `cmake` 和 `ctest`。以下命令适用于 CMake 使用 Visual Studio 生成器的环境，均从仓库根目录运行。

单独构建库时，使用以下命令。

```powershell
cmake -S sw -B build
cmake --build build --config Release
```

修改示例或界面行为时，可以构建并运行相关示例。

```powershell
cmake -S examples -B examples/build
cmake --build examples/build --config Release
```

例如，运行 `.\examples\build\01_helloworld\Release\01_helloworld.exe` 启动 Hello World 示例。

单元测试采用与 [Windows CI](./.github/workflows/unit-tests.yml) 相同的 Release 配置。

```powershell
cmake -S tests -B tests/build
cmake --build tests/build --config Release
ctest --test-dir tests/build -C Release --output-on-failure
```

## 代码与提交约定

- 保持 C++14 兼容，源码使用 UTF-8。遵循适用的 `.clang-format` 和 `.editorconfig`，类、方法、属性和枚举使用 PascalCase，私有字段使用 `_camelCase`，Doxygen 注释使用中文。
- 行为变更需要测试时，将针对性测试放在 [`tests/unit/`](./tests/unit/)。涉及控件、布局或输入的改动，也可在相关示例中手动验证。
- [`docs/`](./docs/) 和 [`single_header/`](./single_header/) 由 GitHub Actions 生成。请在 [`sw/inc/`](./sw/inc/) 和 [`sw/src/`](./sw/src/) 等源文件中修改对应代码或 Doxygen 注释。
- 提交消息使用 Conventional Commits 和简洁的中文摘要，例如 `fix(layout): 修复隐藏子控件的测量行为`。范围可省略。较复杂的改动在提交正文中说明原因和实现方式，代码改动与测试改动分别提交。

## 提交 PR

1. 在 GitHub 上 fork 项目并克隆自己的 fork。将原仓库添加为 `upstream`，从最新的 `upstream/dev` 创建工作分支。

   ```powershell
   git remote add upstream https://github.com/Mzying2001/sw.git
   git fetch upstream
   git switch -c my-change upstream/dev
   ```

2. 完成修改和验证后，提交改动并将工作分支推送到自己的 fork。
3. 在 GitHub 上创建 PR，将目标仓库选为 `Mzying2001/sw`，常规贡献的目标分支（base）选为 `dev`。用模板说明变更及原因、验证步骤和结果，以及适用的兼容性影响。如有关联 Issue，用 `#编号` 引用。
