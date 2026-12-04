# 成员 A · D10 快速插入的焦点、菜单和快捷键

2026-12-03，在 Ubuntu 24.04（WSL）、Qt 5.15.13、Caneda 0.4.0 的 X11 窗口中，从空白原理图验证。以 `37c7bfc3` 为对照运行同一组操作，按 `I` 输入 `resistor` 后，旧版本未选中 Resistor。修复后，快速插入优先选中名称完全匹配的条目；输入部分名称时，选中第一个可插入的匹配项。分类和元件库行只负责导航。

| 入口与操作 | 修复版实测结果 |
| --- | --- |
| 在原理图按 `I`，输入 `resistor`，按 Enter，在 (-40, 0) 单击并按 Esc | 弹窗打开时搜索框取得焦点；选中 Resistor，画布在目标位置出现元件并取得焦点。 |
| 点击 Tools → Quick insert，分别搜索无匹配的 `zzznomatch` 和仅匹配分类的 `^Components$`，按 ↓ 和 Enter | 焦点留在搜索框，弹窗保持打开，可以用 Ctrl+A 替换搜索词。 |
| 在同一弹窗将搜索词改为 `resistor`，按 ↓、Enter，在 (40, 0) 单击并按 Esc | ↓ 将焦点交给当前 Resistor 行；确认后第二个元件落在目标位置，焦点回到画布。 |

同次桌面构建还通过了已有的 [D3 元件侧栏焦点回归](MEMBER_A_D3.md)。本次 D10 快速插入修复仍待在含该修改的 API 26 PC 调试 HAP 中复测。

## 复跑

从仓库根目录运行。下例使用已完成桌面构建及安装的 Caneda，`build` 指向生成了 `config.h` 的 CMake 目录；`caneda` 指向安装的可执行文件。在有 X11 显示的会话中运行。

```sh
checkout="$PWD"
work=$(mktemp -d)
(cd "$work" && qmake "$checkout/tests/schematic/d10/probe.pro" CANEDA_BUILD="$build" && make)
XDG_CONFIG_HOME="$work/config" XDG_DATA_HOME="$work/data" \
  QT_QPA_PLATFORM=xcb QT_PLUGIN_PATH="$work/plugins" "$caneda" -plugin caneda_d10
```

通过时退出码为 0。修复版的运行输出如下。

```text
shortcut placed component at QPointF(-40,0)
menu action placed component at QPointF(40,0)
```
