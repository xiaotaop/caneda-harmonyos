# D21 仿真复测与交付归档

2026-12-14，成员 B。包含 D19 的演示数值对照、D20 的波形讲解口径，以及 D21 在最新可安装 ARM64 调试包上的实测。正式签名包仍需单独复验。

## ARM64 候选包实测

组长分发的 `caneda-1.0.0-arm64-v8a-d18-b6-test-debug.hap` 包含 #64，源码 `fec57ab5eb80df2ab8143d54ac79e0af19a8b200`，SHA-256 `010FA1C7C56884745F953A647991E4DB37503BBE060A6DCF59C0B99C6E65D572`。包名 `com.caneda.desktop`，版本 1.0.0 (1000000)。DevEco MateBook Pro 模拟器运行 HarmonyOS 7.0.0.107 (SP8)，API 26、aarch64，升级安装后 `updateTime=1797229169291`，包内 ngspice 47。[组长分包](https://github.com/xiaotaop/caneda-harmonyos/releases/tag/untagged-ab12043b48364158a522) · [安装和复算记录](evidence/b-d21/arm-checkpoints.txt)

| 运行 | 导出结果 | 检查点 |
| --- | --- | --- |
| RC 低通，14:20:00 | 719 点，0–7 ms。[RAW](evidence/b-d21/arm-rc.raw.gz) | 5/5 通过，最大偏差 0.000398 V |
| RC 恢复，14:20:28 | 719 点，时间、`v(in)`、`v(out)` 与本轮首次 RC 逐点一致。[RAW](evidence/b-d21/arm-retry.raw.gz) | 5/5 通过 |
| 二极管整流，14:21:00 | 6,008 点，0–60 ms。[RAW](evidence/b-d21/arm-diode.raw.gz) | 3/3 通过，最大偏差 0.093940 V |

同进程先运行 RC，关闭波形页后临时删除 Sim1。应用显示 `Missing simulation profile`，点击查看波形仍停留在原理图。撤销后模拟并导出新的 RAW，前后 PID 均为 5780。两套原始样例与 D18 ARM64 归档的时间和电压逐点一致。整流 40–60 ms 的峰峰纹波约 0.3611 V，C5 验收容差待确认。[失败轮截图](evidence/b-d21/arm-missing-profile.jpeg) · [D18 对照](MEMBER_B_D18.md)

## 1 kΩ 和 2 kΩ 演示对照

包内原样例的 R1 为 1 kΩ。演示副本只把 R1 改为 2 kΩ，C1 保持 1 µF。脉冲约在 1 ms 从 0 V 升至 5 V，电容从输入阶跃开始充电。下表的 3 ms 读数用相邻 RAW 采样点线性插值，7 ms 为最后一个采样点。

| 图纸 | 时间常数 | `v(out)` 在 3 ms | `v(out)` 在 7 ms | 数值来源 |
| --- | ---: | ---: | ---: | --- |
| 原样例 1 kΩ | 1 ms | 4.3230 V | 4.9876 V | 本轮 ARM64 RAW |
| 演示副本 2 kΩ | 2 ms | 3.1601 V | 4.7510 V | D18 桌面 libngspice 36 对照。[RAW](evidence/b-d21/desktop-rc-2k.raw.gz) |

现场可用 3 ms 的差异讲清电阻加倍后的充电速度。两条曲线都向 5 V 变化。2 kΩ 的演示结果与原样例使用不同的电阻值，原样例的 1 kΩ 检查点仅用于原样例验收。[D19 演示](https://github.com/xiaotaop/caneda-harmonyos/pull/69) · [D20 复核](https://github.com/xiaotaop/caneda-harmonyos/pull/70)

## 发布交接

- 主分支 `1e7d79f` 自 D18 测试基线起，仿真源码、平台构建脚本及仿真探针无差异。截断 RAW 拒绝和 ngspice 运行中断后重试沿用 D18 桌面实测记录。[D18 抽测](MEMBER_B_D18.md)
- 构建号 1000000 的 D18 ARM64 APP 已有验签和文件传输记录，AGC 入库和合法性校验待确认。品牌 PR #68 描述的构建号 1000001 仍待发布签名，仓库暂无该构建的可安装 ARM64 HAP。[D18 包体核对](MEMBER_C_D18_MATERIAL_PACKAGE_AUDIT.md) · [品牌更新 #68](https://github.com/xiaotaop/caneda-harmonyos/pull/68)
- 最终签名包仍需在 ARM64 复跑两套样例和错误恢复，并记录实际包号、SHA-256、每轮 RAW 与截图。设备上的引擎中途中断、截断 RAW 拒绝仍待专项复测。[同包复验步骤](MEMBER_B_D12.md#同一候选-hap-的复验和取证)
