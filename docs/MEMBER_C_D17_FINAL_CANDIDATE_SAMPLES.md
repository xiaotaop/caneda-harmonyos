# 成员 C · D17 统一候选包两套样例复跑

- 日期：2026-12-10
- 计划项：D17「在最终候选包复跑两套样例」
- 设备：DevEco Studio 模拟器 `127.0.0.1:15557`，HarmonyOS 7.0.0.107 / API 26 / x86_64 / 2in1
- 结论：**组长统一候选 HAP 上，RC 低通与二极管整流均完成打开、仿真、波形显示和 RAW 数值核对。**

## 1. 被测包与安装

| 项目 | 值 |
|---|---|
| 文件 | `caneda-d17-team-candidate-x86_64.hap`（组长提供） |
| 源码 | `6ac2829ab22f4869e2d8b332e3f92b0ceaadeb1e`，含 #57 保存错误提示修复与 #59 波形读取修复 |
| 大小 | 41,407,724 字节 |
| SHA-256 | `27BFA52E072A02921FB987B215B21283E095469489BEC397A2CC764B5C333A23` |
| 包名 / 版本 | `com.caneda.desktop` / `1.0.0 (1000000)` |
| 安装 | `hdc -t 127.0.0.1:15557 install -r <hap>` → `install bundle successfully.` |
| updateTime | `1796881881144` |

先核对下载文件大小与 SHA-256，再重新安装；安装后启动 `QAbility`，用启动参数直接打开包内样例。

## 2. RC 低通样例（2026-12-10 13:52）

打开包内 `rc-lowpass/rc-lowpass.xsch`，点击工具栏 Simulate。

| 步骤 | 结果 | 证据 |
|---|---|---|
| 打开 | 标题 `rc-lowpass.xsch`；R1=1k、C1=1u、V1 脉冲源、Sim1 `tstep=10u tstop=7m` | `final-rc-open.jpeg` |
| 仿真 | 状态条 `Simulation completed. Use Tools > View circuit simulation to view the result.` | `final-rc-sim.jpeg` |
| 波形 | `result.raw` 显示 `v(in)` 与 `v(out)`；时间轴 0–7 ms，`v(out)` 上升至约 5 V | `final-rc-wave.jpeg` |

**RAW 数值核对**：从波形标签执行 `File > Save as to App Storage...` 取回 `result.raw`（53,379 字节，719 点，SHA-256 `265BD761…`），`check_raw_checkpoints.py` 结果 **5/5 通过，最大偏差 0.000398 V**。

## 3. 二极管整流样例（2026-12-10 13:53）

强制停止进程后，用启动参数打开包内 `diode-rectifier/diode-rectifier.xsch`，点击工具栏 Simulate。

| 步骤 | 结果 | 证据 |
|---|---|---|
| 打开 | 标题 `diode-rectifier.xsch`；D1、R1=1k、C1=470u、V1 `Va=10 freq=50`、Sim1 `tstep=10u tstop=60m` | `final-diode-open.jpeg` |
| 仿真 | 状态条 `Simulation completed. Use Tools > View circuit simulation to view the result.` | `final-diode-sim.jpeg` |
| 波形 | `result.raw` 显示 `v(in)` 与 `v(out)`；时间轴 0–60 ms，输入约 ±10 V，输出约 9 V 并带纹波 | `final-diode-wave.jpeg` |

**RAW 数值核对**：取回 `result.raw`（452,775 字节，6,008 点，SHA-256 `3144E70F…`），`check_raw_checkpoints.py` 结果 **3/3 通过，最大偏差 0.093940 V**（容差 0.300 V）。

## 4. 结论与边界

- **组长统一候选 HAP 上两套样例均完成复跑**：打开、仿真、波形显示、RAW 数值核对全部通过。
- **C5 整流纹波基准与容差仍待确认**：本记录只按现有期望值核对三点电压，不新增纹波通过结论。
- 未在本轮复跑 C6（仿真失败后恢复）与 B6 缺库负例；未做正式签名、AGC 上传或材料终审。
- 正式上架 arm64 构建与发布签名仍由组长完成。

## 5. 证据

| 文件 | 内容 |
|---|---|
| `docs/evidence/c-d17/final-rc-open.jpeg` | RC 样例打开 |
| `docs/evidence/c-d17/final-rc-sim.jpeg` | RC 仿真完成状态 |
| `docs/evidence/c-d17/final-rc-wave.jpeg` | RC `v(in)`/`v(out)` 波形 |
| `docs/evidence/c-d17/final-rc.raw` | RC 导出 RAW，719 点，SHA-256 `265BD761…` |
| `docs/evidence/c-d17/final-diode-open.jpeg` | 整流样例打开 |
| `docs/evidence/c-d17/final-diode-sim.jpeg` | 整流仿真完成状态 |
| `docs/evidence/c-d17/final-diode-wave.jpeg` | 整流 `v(in)`/`v(out)` 波形 |
| `docs/evidence/c-d17/final-diode.raw` | 整流导出 RAW，6,008 点，SHA-256 `3144E70F…` |
| `docs/evidence/c-d17/final-raw-check.log` | 两套 RAW 检查点、文件 SHA-256、HAP 与安装信息 |
