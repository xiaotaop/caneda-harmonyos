# 成员 B · D13 鸿蒙模拟器仿真覆盖

2026-12-06。按主干 `2fa533f` 核对实测证据，并在本机复跑 ARM 独立探针。下表按实际运行的包与 ABI 记录覆盖范围。

| 环境与包 | 实际覆盖 | 原始证据 |
|---|---|---|
| ARM64 MateBook Pro、API 26，D7 独立探针 HAP `7a6cfb4c…` | D13 重新安装并运行固定 RC。私有目录 CLI 的 `execve` 返回 13；进程内 libngspice 首轮与坏网表后的重试均取回 719 点，两份 RAW 字节一致。坏网表报告 `unknown subckt`，当前 plot 为 `const`。探针覆盖固定网表与引擎回传。 | [D13 实跑日志、完整包哈希和文件哈希](evidence/b-d13/arm64-probe-recheck.txt) · [D7 探针源码与步骤](../tests/simulation/ohos-hap/README.md) |
| x86_64 PC、HarmonyOS 7.0.0.107、API 26，C 的 D9-b HAP `03B9616E…` 与 D10 HAP `A2431C30…` | 两套包内样例均通过 Caneda 导出网表、使用 libngspice 47 仿真、打开波形、另存 RAW 并经 HDC 取回。RC 为 719 点、5/5 检查点，整流为 6008 点、3/3 检查点。整流实测峰峰纹波 0.361087 V，验收容差待确认。 | [RC 的包与取回记录](MEMBER_C_D9_RC_FLOW.md) · [整流的包与取回记录](MEMBER_C_D10_RECTIFIER_CORRUPT.md) · [同网表数值对照](MEMBER_B_D10.md) |
| x86_64 PC、API 26，组长 D9 Alpha `6261B481…`、重建包 `BCF77B08…` | Alpha 显示 RC 与整流波形。将 R1 输入无效值后，日志仍可打开、波形动作禁用；改成 2 kΩ 后重试可打开本轮波形。重建包覆盖私有目录 2 kΩ 副本退出重启后重开，再仿真得到 719 点。 | [同包失败与重试日志](LEADER_D9_ALPHA_PR30.md) · [重启后重新仿真](LEADER_D9_FILE_BRIDGE.md) |

ARM64 探针与桌面固定网表的 719 个 `time`、`v(out)` 数据对也逐点一致。x86_64 独立探针已有包体校验；x86_64 的运行覆盖来自上表的 Caneda 调试 HAP。[双 ABI 探针结果](MEMBER_B_D7.md)

## 冻结候选 HAP 待验

- 使用同一份包含 [#40](https://github.com/xiaotaop/caneda-harmonyos/pull/40) 的候选 HAP，依次运行原始 RC、整流，并为每一轮取回网表、日志与 RAW。分别核对采样区间、点数、检查点和本轮波形来源，登记 HAP SHA-256、提交、ABI 和 ngspice 版本。[同包取证步骤](MEMBER_B_D12.md#同一候选-hap-的复验和取证)
- 在该包上验收行为源约 1 ms 时中途不收敛、编辑修正、重试和再次运行。中断时保留该轮网表与日志、禁用波形入口；两轮恢复到 7 ms，运行目录独立。现有桌面回归覆盖此用例。上表的鸿蒙失败证据覆盖无效电阻参数后重试。[中途不收敛回归](MEMBER_B_D11.md) · [成员 A 的编辑回归](MEMBER_A_D11.md)
- D11 签名演练 APP 的源码为 `8efae371`，早于 #40。首发发布验证需要冻结候选包的同包证据。当前验收范围为模拟器，真机仿真无记录。[组长 D13 核对](LEADER_D13_RELEASE_GAPS.md)
