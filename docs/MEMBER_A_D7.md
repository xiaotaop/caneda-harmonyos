# D7 原理图属性修改与画布缩放

2026-11-30。组长在 MateBook Pro 模拟器（HarmonyOS 7.0.0.107 SP8、API 26、x86_64）上完成属性修改、缩放和另存重开。成员 A 独立复核该次归档的图纸与截图，并在 Windows Caneda 对同一张图测量缩放倍率。[组长的 HAP 构建信息与操作日志](LEADER_D7_INTEGRATION.md)

## R1 修改后仍能重开

在包内 RC 原理图双击 R1，双击属性表中 `R` 行的 `Value` 单元格，将 `1k` 改为 `2000` 并确认。通过应用私有目录另存为 `113007.xsch`，退出应用，重启并打开该副本。[重开截图](evidence/leader-d7/reopened-copy.jpeg)

用仓库的 [parse_schematic](../tests/files/verify_samples.py) 解析[原始 RC](../tests/files/samples/rc-lowpass/rc-lowpass.xsch) 和[模拟器取回的图纸](evidence/leader-d7/113007.xsch)。按元件标号配对，原样例显式给出的属性中，唯一改变的是 R1 的 `R`，从 `1k` 变为 `2000`。例如 C1 仍为 `1u`。四个元件的类型、库和位置相符，三个命名端口的位置及八条导线的端点均相符。序列化时新增的默认属性未计入原有属性的对比。

取回文件的 Git blob 为 3577 字节，SHA-256 为 `669500cd6ee4169d85a0d578f2e65933add0d0c6a2bb1b54fb025a7b8c457d41`，与模拟器退出前、重开后的记录一致。Windows 检出时可能转换换行符，复核原始哈希时读取 Git blob。

## 放大再缩小

| 环境 | 操作与结果 | 证据 |
|---|---|---|
| 鸿蒙模拟器，组长操作 | 在编辑后的 RC 上依次选择 View → Zoom in、Zoom out，观察到画布先放大，再恢复原大小。日志未记录数值倍率。 | [该次操作记录](evidence/leader-d7/recheck.log) |
| Windows x86_64，成员 A 实测 | 用 D1 构建（Caneda 0.4.0、Qt 5.15.2）打开同一份 `113007.xsch` 副本，触发 View 菜单中的两个动作。对活动画布逐步读取变换矩阵，横轴和纵轴的倍率均为 **1.0 → 1.3 → 1.0**，插件正常退出。 | [实测数据](evidence/a-d7/zoom.json) · [检查代码](../tests/schematic/d7/probe.cpp) |

**桌面复跑。** 使用 [D1 桌面环境](MEMBER_A_D1.md)，将匹配的 Qt 5.15.2 和 MinGW 8.1.0 的 bin 加入 PATH。在空构建目录运行 `qmake <仓库>/tests/schematic/d7/probe.pro -spec win32-g++ CONFIG+=release` 和 `mingw32-make -f Makefile.Release`。将构建目录和 Qt 安装目录各自的 `plugins` 加入 `QT_PLUGIN_PATH`，设置 `QT_QPA_PLATFORM=windows`、`CANEDA_D7_OUTPUT=<已创建的输出目录>`，从程序目录运行 `caneda.exe -plugin caneda_d7 <113007.xsch 副本的绝对路径>`。核对退出码 0 与输出目录中的 `zoom.json`。
