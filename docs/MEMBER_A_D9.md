# D9 撤销、重做与窗口尺寸回归

2026-12-02，成员 A 在 Windows Caneda 上验证了跨窗口尺寸的编辑历史。删除 R1 后放大窗口并撤销，R1 回到原场景坐标并接回原导线；重做再次删除 R1，缩小窗口后仍能撤销并选中它。[逐步记录](evidence/a-d9/undo-resize.json) · [最终窗口](evidence/a-d9/restored.png)

## 复现与判据

打开 [D4 图纸](evidence/a-d4/d4-rc.xsch) 的独立副本。图中 R1 在 (−80, 0)，C1 在 (80, 0)，一条导线连接二者的内侧引脚。下表尺寸为 Qt 逻辑像素。“已接端点”要求导线端点与对应元件引脚位置重合，且双方的连接列表互相包含。

| 操作 | 窗口 | 画布视口 | 元件数 | 已接端点 |
|---|---|---|---:|---:|
| 打开图纸，单击 R1 | 900 × 620 | 598 × 430 | 2 | 2 |
| 按 Delete | 900 × 620 | 598 × 430 | 1 | 1 |
| 调大窗口，按 Ctrl+Z，再单击恢复的 R1 | 1200 × 780 | 898 × 590 | 2 | 2 |
| 执行 Edit 菜单的 Redo | 1200 × 780 | 898 × 590 | 1 | 1 |
| 恢复窗口尺寸，按 Ctrl+Z，再次单击 R1 | 900 × 620 | 598 × 430 | 2 | 2 |

五个状态中 C1 始终在原位，场景始终只有一条导线。撤销后 Redo 可用，重做后 Redo 禁用。改变窗口大小时画布视口随之变化，画布变换矩阵保持一致。画布本身的 Zoom in / Zoom out 另见 [D7](MEMBER_A_D7.md)。

## 环境与复跑

被测应用沿用 [D1 固定构建](MEMBER_A_D1.md)，Caneda 0.4.0、Windows x86_64、Qt 5.15.2，可执行文件 SHA-256 为 `1486d753c933fa27334e03124454cdad5d24b613def64f6064d737ab89d6dd43`。测试分支基于 `020bf86a`；该提交的撤销命令、画布场景和视图实现与桌面固定版本一致。本轮插件退出码为 0。

1. 使用与 D1 匹配的 Qt 5.15.2 和 MinGW 8.1.0，将两者的 bin 加入 PATH。在空构建目录运行 `qmake <仓库>/tests/schematic/d9/probe.pro -spec win32-g++ "CANEDA_BUILD=<含 config.h 的 Caneda 构建目录>" CONFIG+=release`，然后执行 `mingw32-make -f Makefile.Release`。
2. 将上面的图纸复制到新输出目录，保留文件名 `d4-rc.xsch`。设置 `CANEDA_D9_OUTPUT` 为该目录的绝对路径、`QT_QPA_PLATFORM=windows`，将插件构建目录及 Qt 安装目录各自的 `plugins` 加入 `QT_PLUGIN_PATH`。
3. 从应用目录执行 `caneda.exe -plugin caneda_d9 <图纸副本的绝对路径>`。核对日志中 `error` 为空、五组计数符合上表，并查看最终截图。[测试代码](../tests/schematic/d9/probe.cpp)

**鸿蒙 Alpha 进度。** [#31 的同包联调](LEADER_D9_ALPHA_PR30.md)覆盖了 D8 仿真动作、失败与重试，[#32 的重建包](LEADER_D9_FILE_BRIDGE.md)覆盖了文件选择、沙箱重开与波形。D9 这组窗口和撤销操作仍待在鸿蒙模拟器复测。第一周里程碑中，从空白图放置元件并连线的模拟器记录也待补，可在同一 HAP 上先按 [D4](MEMBER_A_D4.md) 建图，再执行上表操作。
