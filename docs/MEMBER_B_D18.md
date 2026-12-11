# D18 波形与错误恢复抽测

2026-12-11，成员 B。设备抽测使用组长分发的 `caneda-1.0.0-arm64-v8a-preview-debug.hap`（源码 `6ac2829ab22f4869e2d8b332e3f92b0ceaadeb1e`），SHA-256 `41330701772d123d48900f9a43df793e52529d3fdba5094842a613ced299ec35`。在 DevEco Studio MateBook Pro 2in1 模拟器安装并运行，环境为 HarmonyOS 7.0.0.107（SP8）、API 26、aarch64，Caneda 1.0.0 (1000000)，包管理器回读 `updateTime=1796952729749`，包内引擎为 ngspice 47。[组长分包说明](https://github.com/xiaotaop/caneda-harmonyos/releases/tag/untagged-d0edbf24f0a781c1faa6)

## ARM64 预览包

| 样例 | 波形与导出 | 检查点 |
| --- | --- | --- |
| RC 低通 | 09:33，719 点，0–7 ms，显示 `v(in)` 和 `v(out)`。[RAW](evidence/b-d18/arm-rc.raw.gz) | 5/5 通过，最大偏差 0.000398 V |
| 二极管整流 | 09:35，6,008 点，0–60 ms，显示输入和滤波输出。[RAW](evidence/b-d18/arm-diode.raw.gz) | 3/3 通过，最大偏差 0.093940 V |
| RC 恢复轮 | 09:36，719 点，时间、输入电压和输出电压与首次 RC 逐点一致。[RAW](evidence/b-d18/arm-retry.raw.gz) | 5/5 通过，最大偏差 0.000398 V |

三份 RAW 均从波形标签经 **File → Save as to App Storage…** 另存，由 HDC 取回并复算。与 D17 x86_64 统一包的 RAW 相比，两套样例时间网格一致，RC 与整流的 `v(out)` 最大差分别为 1.87 × 10⁻¹⁴ V 和 1.88 × 10⁻¹³ V。整流 40–60 ms 的峰峰纹波为 0.361087446 V，C5 验收容差仍待确认。[ARM64 安装与复算输出](evidence/b-d18/arm-checkpoints.txt) · [x86_64 统一包回归](MEMBER_C_D17_FINAL_CANDIDATE_SAMPLES.md)

在同一个 Caneda 进程（PID 6788）中先成功运行 RC，再临时删除图纸里的 Sim1 并发起仿真。界面提示 `Missing simulation profile`，点击波形入口仍停在原理图。撤销删除后重新仿真并打开新波形，取回上表恢复轮 RAW。操作在内存中进行，未覆盖包内样例。[失败轮界面](evidence/b-d18/arm-missing-profile.jpeg) · [恢复后波形](evidence/b-d18/arm-recovered-waveform.jpeg)

## 最新主分支桌面回归

从 `22f59f9065f07d18f241f3aeab90e741e691f4b7` 构建 Ubuntu 22.04 x86_64 版，使用 Qt 5.15.3、Qwt 6.1.4 和 libngspice 36。RC 和整流各跑两轮，结果逐点一致，Qwt 曲线与对应 RAW 一致。两份 x86_64 统一候选包的 RAW 也能在本次构建中正确绘制。D9 截断样例会给出错误提示，关闭后窗口可用。

用行为源探针触发 ngspice 在 1 ms 中断，失败轮保留 `Timestep too small` 日志，未生成 RAW，波形入口禁用。修正表达式后两次运行均到达 7 ms，各 708 点，与故障前逐点一致。[引擎中断复跑](MEMBER_B_D11.md#复跑) · [两套样例复跑](MEMBER_B_D15.md#桌面复跑步骤)

设备测试覆盖 ARM64 调试预览包的配置错误和恢复。ngspice 中途异常通过桌面专项回归，正式签名包上的复验仍待完成。
