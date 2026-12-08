# Caneda D14 · 功能冻结与缺陷分工

2026-12-07，北京时间。首发面向华为应用市场 **PC/2in1**，团队使用 DevEco Studio PC 模拟器验收。首发范围包括原理图绘制、工程保存与重开、包内 ngspice 仿真与波形查看，以及 RC 低通和二极管整流两套包内示例。冻结后按组内约定，只纳入阻断或严重缺陷修复、发布材料和自动化测试改动。

## 冻结基线

- 发布分支为 `release/harmony-first`，D15 首个候选包以主干提交 `c1f8217c05e5e6fc35f7a9672a7cda219cdb7f1b` 为构建基线。该提交的桌面构建和 Stage 生成器 CI 已通过。候选包的模拟器验收从 D15 开始，按实际 HAP 哈希记录结果。[冻结提交](https://github.com/xiaotaop/caneda-harmonyos/commit/c1f8217c05e5e6fc35f7a9672a7cda219cdb7f1b) · [CI](https://github.com/xiaotaop/caneda-harmonyos/actions/runs/47738827725/job/146365056927)
- 基线已包含 #39 快速插入焦点及快捷键修复、#40 仿真中断后拒绝部分波形修复，以及 #47 上架资料核对、#46 与 #49 验证汇总。#39、#40 在 D15 候选 HAP 上做专项复测。[#39](https://github.com/xiaotaop/caneda-harmonyos/pull/39) · [#40](https://github.com/xiaotaop/caneda-harmonyos/pull/40) · [D13 首发材料核对](LEADER_D13_RELEASE_GAPS.md)
- #48 的窗口和键鼠覆盖记录已合入 `main`。[#48](https://github.com/xiaotaop/caneda-harmonyos/pull/48)
- #50 的 D14 两套样例复跑记录已获组长批准，待合并。被测调试包的源码为成员 C 的 Alpha 构建基线 `0a0df52c`。提交 `7698a154` 已归档安装成功输出、设备包的 `updateTime`、两次启动 PID 和运行目录，可结合两份 RAW 追溯同一次安装下的两套流程。模拟器上的已安装 HAP 无法通过 shell 回读，设备侧哈希无法直接校验。D15 验收使用组长从 `c1f8217c` 构建的新 HAP。[#50 安装与运行记录](https://github.com/xiaotaop/caneda-harmonyos/blob/7698a154ce88e1f1558813f6cc18dfd03ca41b45/docs/evidence/c-d14/d14-install-and-runtime.log) · [#50 批准记录](https://github.com/xiaotaop/caneda-harmonyos/pull/50#pullrequestreview-6216864911)

## 缺陷负责人

| 缺陷 | 主责 | D15 复核与修复判据 |
| --- | --- | --- |
| C-D4-01（A8）保存失败重复弹空框 | 成员 C，组长协助核对平台文件桥接 | 复跑只读目标保存失败，记录提示和随后编辑、另存的结果。修复验收要求只弹一次可读错误提示，编辑和另存可继续。写入或关闭失败分支单独保留待验。[D11 保存失败复测](MEMBER_C_D11_SAVE_FAILURE_CANCEL.md) |
| C-D4-02（B6）缺库符号仅写日志 | 成员 C，成员 A 协助界面提示 | 复跑缺库工程。修复验收要求清楚提示缺失符号，同时可打开工程并检查其余元件。[D10 负例记录](MEMBER_C_D10_RECTIFIER_CORRUPT.md) |

两项按验收表保留中等严重度。D15 若发现工程无法保存或重开、数据被破坏，或任一首发核心流程受阻，由主责成员提交证据，组长复判严重度并安排修复。需要纳入候选包的修复按原审核流程合入，随后记录新的候选源码提交和 HAP 哈希。[验收与缺陷清单](MEMBER_C_ACCEPTANCE.md#缺陷清单)

## D15 候选包回归

| 主责 | 同一候选 HAP 上的工作 |
| --- | --- |
| 组长 | 从冻结提交构建 x86_64 调试 HAP，归档构建日志和 SHA-256，核对包名、版本、设备声明、两套样例和包内 ngspice。做安装启动、退出重启及窗口恢复，向三位成员提供同一份 HAP。D11 签名演练 APP 对应 `8efae371`，仅用于签名流程参考。[构建说明](../platform/harmonyos/README.md) · [D10 窗口恢复](LEADER_D10_WINDOW_RELEASE.md) |
| 成员 A | 回归空白建图、放置与连线、修改属性、撤销重做及缩放。补验 #39 的快速插入、键盘选择、关闭菜单后焦点恢复。[交互与失败后编辑记录](MEMBER_A_D11.md) · [#48](https://github.com/xiaotaop/caneda-harmonyos/pull/48) |
| 成员 B | 重跑 RC 和整流并取回网表、日志及 RAW。补验 #40 的中断、修正后重试及重复运行。由 B 提供 C5 纹波基准与容差的依据，组长确认前维持部分通过。[仿真复验步骤](MEMBER_B_D12.md) · [仿真覆盖](MEMBER_B_D13.md) |
| 成员 C | 执行 D1 干净安装，复测新建保存、覆盖保存、R1 改为 2 kΩ 后另存并重开，以及缺库与保存失败。配合 B 核对 C6 失败后的编辑、保存与恢复，记录实际覆盖情况。[D13 验收汇总](MEMBER_C_D13_SIMULATOR_SUMMARY.md) |

D17 最终截图由 A 在候选包上取图，沿用 D13 已归档的 AGC 草稿提示。提交前由组长核对正式图标、权限、隐私和 AGC 发布字段，C 核对候选包开源清单，B 提供仿真能力与限制说明。[D13 材料缺口与截图规格](LEADER_D13_RELEASE_GAPS.md) · [开源清单](OPEN_SOURCE_NOTICES.md)
