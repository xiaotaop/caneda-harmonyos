# D17 鸿蒙 PC 首发版仿真功能与限制

2026-12-10，成员 B。供首发材料终审和统一候选包复验使用。

## 商店仿真文案

Caneda 在鸿蒙 PC 上可以从原理图生成 SPICE 网表，使用内置的 ngspice 47 运行仿真，并在应用内查看电压波形、网表和运行日志。应用自带 RC 低通和二极管半波整流两套示例，可直接打开并运行瞬态仿真。波形可另存为 RAW 文件，便于复核采样结果。[商店材料](STORE_LISTING_DRAFT.md) · [仿真与导出步骤](MEMBER_B_D12.md)

## 样例实测范围

成员 C 在 DevEco Studio 的 HarmonyOS 7.0.0.107、API 26、x86_64 PC/2in1 模拟器上运行了两套样例。测试包由成员 C 从 `9328c723` 加 #57 补丁构建，SHA-256 为 `248AD9F389E5B46EFB60F047A915170EF97233BB3D1BC37504DE0C6FBDB58D07`。下表来自独立复算的导出 RAW。两套样例的时间、`v(in)` 和 `v(out)` 与各自 D14 归档逐点一致。截图和 RAW 的运行轮次关联仍待补齐。[D17 自建包证据](https://github.com/xiaotaop/caneda-harmonyos/blob/a781070b9e0c805fe5a2bb4f2a8c8447ae55231e/docs/MEMBER_C_D17_FINAL_CANDIDATE_SAMPLES.md) · [组长复核](https://github.com/xiaotaop/caneda-harmonyos/pull/60#pullrequestreview-6274214519) · [D14 数值对照](MEMBER_B_D14.md)

| 样例 | 采样范围 | 样例检查点 |
| --- | --- | --- |
| RC 低通 | 719 点，0–7 ms | 5/5 通过，最大电压偏差 0.000398 V |
| 二极管整流 | 6,008 点，0–60 ms | 3/3 通过，最大电压偏差 0.093940 V |

整流示例在 40–60 ms 的实测范围为 8.8884–9.2495 V，峰峰纹波约 0.3611 V。该值可作为复跑参考，C5 的纹波验收基准与容差仍待组长确认。整流检查点是固定样例的 ngspice 参考值。[样例检查点](../tests/files/samples/expected.json) · [D15 纹波依据](MEMBER_B_D15.md#c5-整流纹波参考)

## 首发限制

- 当前设备证据覆盖 API 26、x86_64 PC/2in1 模拟器上的两套瞬态样例。真机、其他架构、其他分析类型和用户自定义模型待单独验证。
- D16 修复已合入主分支。截断、错误点号或无效数值的 ASCII RAW 会提示错误，桌面回归已通过。重复运行、中断后重试及 C6 恢复流程仍需在统一候选包上复验。[D16 回归](MEMBER_B_D16.md) · [D15 中断恢复](MEMBER_B_D15.md)
- 仿真结束时应确认本轮结果能够打开，并能从应用存储取回所需的网表、日志与 RAW。D15 曾出现仿真报告完成但宿主暂时无法读取输出的情况，根因待定位。[D15 模拟器记录](MEMBER_C_D15_CLEAN_INSTALL.md)

## 统一候选包复验

组长提供的 `caneda-d17-team-candidate-x86_64.hap` 源码为 `6ac2829ab22f4869e2d8b332e3f92b0ceaadeb1e`，包含 #57 与 #59，41,407,724 字节，发布 SHA-256 为 `27BFA52E072A02921FB987B215B21283E095469489BEC397A2CC764B5C333A23`。成员 C 已在该统一包复跑两套样例并归档 RAW。ARM64 预览包的波形与错误恢复抽测见 [D18 记录](MEMBER_B_D18.md)。[组长附件](https://github.com/xiaotaop/caneda-harmonyos/pull/60#issuecomment-7576174311)

安装后逐轮记录包哈希、API、ABI、运行目录和安装输出。每轮保存同一运行的波形截图、网表、日志和 RAW，按样例检查点复算，并从同一包完成重复仿真与中断后重试。[同包取证步骤](MEMBER_B_D12.md#同一候选-hap-的复验和取证)
