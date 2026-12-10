# D15 · 候选包窗口与原理图交互回归

2026-12-08，成员 A。组长在 [D14 冻结分工](LEADER_D14_FEATURE_FREEZE.md) 中指定以 `c1f8217c05e5e6fc35f7a9672a7cda219cdb7f1b` 构建并分发同一份 x86_64 调试 HAP。记录本次检查时，尚未收到该 HAP 和组长发布的 SHA-256。下表各项均待在同一包上执行。

| 待测操作 | 判据与需保留的证据 |
| --- | --- |
| 空白建图、放置 R1 和 C1、连线、保存重开 | 重开后点选两元件，核对导线仍连接原引脚，保留保存的图纸。 |
| 修改 R1 属性 | 将 1 kΩ 改为 2 kΩ，另存并重开，核对画布或属性框实际显示 2 kΩ。 |
| 调整窗口后撤销、重做，放大、缩小 | 删除 R1，改变窗口大小后撤销，再重做、撤销。核对原位点选、连接和缩放恢复。 |
| #39 快速插入和键盘焦点 | 分别由 I 键和 Tools 菜单进入，搜索、用方向键与 Enter 选择，放置后按 Esc。另测取消菜单，核对后续键盘输入落在哪个控件。 |
| 配合 C 复核 B6 缺库提示 | 打开同一负例，记录界面是否指出缺失的符号、R1/C1/Sim1 是否仍能查看，以及提示出现的位置和时机。 |

## 模拟器实测环境

在独立的 2in1 实例 `CanedaPC26` 上冷启动 API 26 PC 镜像，使用 HDC 连接到来宾系统。以下为设备回读值。尚未安装团队候选 HAP。

| 设备检查 | 实际输出 |
| --- | --- |
| `param get bootevent.boot.completed` | `true` |
| `param get const.ohos.apiversion` | `26` |
| `param get const.product.software.version` | `emulator 7.0.0.107(SP8DEVC00E47R1P3)` |
| `uname -m` | `x86_64` |
| `hidumper -s RenderService -a screen` | 屏幕 0 已开启，渲染和物理分辨率均为 3120 × 2080，当前模式 60 Hz。 |

## B6 冻结版桌面对照

在 Ubuntu 24.04 的 Qt 5.15.13（offscreen）运行 D14 的冻结版 Caneda，打开[缺库图纸](../tests/files/corrupt/missing-library.xsch)的副本。图纸引用了 `MissingLib` 中的 `Voltage Source Pulse`。打开后日志写出缺失元件名，主窗口显示工程。按图纸范围缩放后，画布上可见 R1（1 kΩ）、C1（1 µF）及 Sim1，原电压源处没有脉冲源符号。打开约 1.5 秒时仅主窗口可见，状态栏为空，未见提示缺失元件的对话框。[本次窗口截图](evidence/a-d15/b6-desktop.png)

```text
Caneda SHA-256     9c6dfc2801e2c566ad4f9bd7cbcdfc300c70e86b9c3dd003e1fb8b8685d8fa28
图纸副本 SHA-256    768e10e29ff80ceb0b851cad8e545aaf2b74da988aa444c4875f87807133ab3c
Warning: Found unknown element "Voltage Source Pulse" , skipping...
Visible window: Caneda::MainWindow "missing-library.xsch[*] - Caneda"
Status bar: ""
Active modal: QWidget(0x0)
```

该桌面现象与 [成员 C 的 B6 记录](MEMBER_C_D10_RECTIFIER_CORRUPT.md) 一致。候选包还需单独验证界面提示。[D14 六项桌面交互结果](MEMBER_A_D14.md)
