# 桌面演示

在 Windows 的真实桌面上直接做演示标注，不需要先截图。功能由已安装的官方「截图与录屏」插件提供，本插件是一个使用 C++17 和官方 `winshun.h` SDK 编写的轻量常驻入口。

## 截图

![](assets/2026-12-19_23-15-32.webp)


![](assets/2026-12-19_23-15-45.webp)


## 使用
1. 在 Win顺输入 `draw`、`演示` 或 `demostration`，执行「桌面演示」。
2. 也可以在「设置 → 插件 → 桌面演示」给该命令录一个快捷键；`shortcutRuns` 会在按下时直接开始或退出，不打开搜索框。

进入后可以直接在鼠标指向的实时桌面上操作：

- 画笔、荧光笔、直线、箭头、矩形、椭圆、文字、序号；
- 六种颜色、线宽调整、撤销、重做和清屏；
- 激光笔（`X`）、白板（`W`）、黑板（`K`）；
- 多显示器与不同 DPI；
- 「穿透」模式下保留笔迹并操作下方程序，再点一次回到画笔。

按 `Esc` 或右键会结束当前文字/选择、关闭白板并逐级退回；需要完全结束演示时，再执行一次本插件、再次按所设快捷键，或点工具条右端的关闭按钮。工具条的 `H` 可收起/展开。

## 依赖与复用

- 需要 Win顺 0.85.0 或更新版本。
- 需要安装并启用官方插件「截图与录屏」（`winshun.capture`）。
- 通过 Win顺宿主工具 `screenshot` 的 `present` 项启动实时桌面演示，不复制或修改截图插件的代码和程序。
- 本插件的查询只返回入口；只有用户按 Enter 或触发命令动作时才启动演示。

## 权限

- `winshun:open`：调用 Win顺的 `screenshot` 宿主工具，把启动请求交给截图插件。

不创建独立窗口、不注册低级键鼠钩子、不申请提权、不访问剪贴板和文件。

## 数据与失败处理

- 本插件不保存运行数据。画笔颜色、线宽、工具条位置等由截图插件管理。
- 截图插件未安装或未启用时，Win顺会打开对应的插件库条目或插件卡片，本插件同时在底栏说明原因。
- Win顺或截图插件返回错误时不会伪造成功状态，会显示具体错误信息。
## 构建

需要 Visual Studio 的 C++ x64 生成工具。在 “x64 Native Tools Command Prompt” 中进入插件根目录执行：

```bat
cl /nologo /std:c++17 /utf-8 /O2 /MT /EHsc /DUNICODE /D_UNICODE src\main.cpp /Fe:ll.demostration.exe
```

命令使用 C++17、`/O2`、`/MT` 和 `/utf-8` 编译，输出 `ll.demostration.exe`。构建产生的 `.obj` 和调试文件不进入发布包。

## 文件

- `plugin.json`：命令、快捷键直启和最小权限声明。
- `ll.demostration.exe`：编译后的常驻插件入口。
- `src/main.cpp`：查询、动作与失败处理。
- `src/winshun.h`：Win顺官方 C++ 单头文件 SDK。
- `LICENSE`：本项目的 MIT 许可证。
- `THIRD-PARTY-NOTICES.md`：Win顺 C++ SDK 的第三方许可声明。
- `.github/workflows/release.yml`：推送版本标签后检查、打包并创建 GitHub Release。
- `DEVELOPMENT.md`：Win顺插件开发约束。

## 插件库发布

- 作者：`flyfeia`
- 仓库：<https://github.com/flyfeia/winshun-demostration>
- 发布标签：`v1.0.0`
- 安装包：`ll.demostration-1.0.0.wsplugin`
- 插件库条目启用 `autoUpdate`，分类为 `windows` 和 `productivity`。
- 包含原生可执行文件，按 Win顺插件库规则属于“未审核原生插件”；用户安装和每次更新时都需要确认。

推送 `v1.0.0` 标签后，工作流会生成 Release 附件。随后使用官方 `tools/entry.py` 生成 `plugins/ll.demostration.json`，再向 `LingCore/WinShun-plugins` 提交仅新增该条目的 PR。

## 许可证

本项目使用 MIT License，详见 `LICENSE`。所用的 Win顺 C++ SDK 同样使用 MIT License，详见 `THIRD-PARTY-NOTICES.md`。
