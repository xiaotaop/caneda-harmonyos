# D16 · 快速插入取消与缺库图纸保存

2026-12-09，成员 A。测试使用冻结提交 `c1f8217c` 的 Caneda 0.4.0 桌面构建，SHA-256 为 `9c6dfc2801e2c566ad4f9bd7cbcdfc300c70e86b9c3dd003e1fb8b8685d8fa28`，环境为 Ubuntu 24.04、Qt 5.15.13。组长统一候选 HAP 的交互验收仍待分包。[冻结分工](LEADER_D14_FEATURE_FREEZE.md) · [候选包交接](https://github.com/xiaotaop/caneda-harmonyos/pull/56)

## #39 取消后继续编辑

在 X11 空白原理图运行[扩展后的 D10 探针](../tests/schematic/d10/probe.cpp)。两次取消均检查弹窗已关闭、画布取得焦点，并在空白处单击核对元件数。随后从同一入口重新打开并确认放置，整组退出码为 0。[构建与运行命令](MEMBER_A_D10.md#复跑)

| 入口与取消时的焦点 | 取消后单击空白画布 | 重新打开并确认 |
| --- | --- | --- |
| I 键，输入 resistor，留在搜索框按 Esc | 仍为 0 个元件 | 放置电阻于 (−40, 0) |
| Tools → Quick insert，输入 resistor，按 ↓ 进入结果树后按 Esc | 仍为 1 个元件 | 放置第二个电阻于 (40, 0) |

这两个入口均可在取消后继续编辑。未发现需要修改快速插入代码的桌面阻断。

## B6 · 保存会改写未编辑的缺库元件

1. 复制[缺库样例](../tests/files/corrupt/missing-library.xsch)，用相同桌面构建打开该副本。本项使用 Qt offscreen。
2. 在画布单击位于 (240, 100) 的 R1，确认只选中该元件，按 Delete，再按 Ctrl+S。
3. 比较保存前后的 XML。在 (80, 220) 的电压源从未被选中，保存后其符号引用和脉冲参数均已丢失。R1 已按操作删除，C1、Sim1 仍可在文件中定位。[实际保存的副本](evidence/a-d16/b6-after-save.xsch)

| (80, 220) 处的 XML 字段 | 保存前 | 保存后 |
| --- | --- | --- |
| name / library | Voltage Source Pulse / MissingLib | 两个字段均为空 |
| label | V1 | 1 |
| 脉冲参数 | V1、V2、td、tr、tf、PW、per | 七项均缺失 |

[D15 的 B6 复核](https://github.com/xiaotaop/caneda-harmonyos/pull/56)记录了打开时的提示问题。本次增加了保存后的数据丢失证据。按冻结分工，由组长复判严重度、文件主责 C 跟进。复验时应在候选包上打开新的图纸副本，编辑另一个元件后保存，对照原件检查缺库元件的名称、库和全部原始属性是否保留。
