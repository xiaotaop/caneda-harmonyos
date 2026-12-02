# 成员 C · D9 完整 RC 流程验证

- 日期：2026-12-02
- 分支：`feature/c-d9-rc-flow`
- 计划项：D9「验证完整 RC 流程」
- 结论：**通过**。在与 B 的 `CANEDA_EMBEDDED_NGSPICE` 合流后的代码上重建带包内 ngspice 的 HAP，模拟器内完成「打开包内 RC 样例 → 生成网表 → 跑仿真 → 波形显示 → 五点读数」，五个检查点全部在 `expected.json` 容差内。

## 1. 环境与产物

| 项目 | 值 |
|---|---|
| 设备 | DevEco Studio 模拟器 `127.0.0.1:5555`，HarmonyOS 7.0.0.107 / API 26 / x86_64 / 2in1 |
| 被测 HAP | `entry-default-unsigned.hap`，41,469,876 字节，SHA-256 `F86B2C6EC7CF91828066DEB50ABFFFEA9B42301F18EA440219113235FDADA5A3` |
| 构建 | `platform/harmonyos/build_caneda_hap.ps1 -NgspiceStage <stage>`；Qt for HarmonyOS 5.15.16 + Qwt 6.1.6 + ngspice 47（x86_64 OHOS 共享库） |
| ngspice 共享库 | 8,637,272 字节，SHA-256 `AF8D07F39F9E0AD4CB13B25D508A93A271B33AE4B8C9A1D44316ADE71B0BE120`，SONAME `libngspice.so` |
| 安装 | `bm uninstall` + `hdc install -r`（干净安装），`updateTime=1796198340156` |
| 进程 | PID `17705` |

包内库与链接关系：

```
entry/libs/x86_64/libcaneda.so   → NEEDED libngspice.so（含 ngSpice_Init 等引用）
entry/libs/x86_64/libngspice.so  7,305,520 字节（hvigor DoNativeStrip 后）
```

`libngspice.so` 的 ELF 头为 `ELF64 / Advanced Micro Devices X86-64`，`NEEDED` 只有 `libc++_shared.so` 与 `libc.so`；
`ngSpice_Init`、`ngSpice_Circ`、`ngSpice_Command`、`ngSpice_CurPlot`、`ngGet_Vec_Info`、`ngSpice_Reset` 均为定义符号。

## 2. 为什么要自己出这一份包

仓库当前的统一 Alpha 包由组长在 D9 另建。C 这一步依赖的仿真后端来自 B 的 `CANEDA_EMBEDDED_NGSPICE`
（已随 PR #28 合入 `main`），但**编译期需要 `-DCANEDA_NGSPICE_STAGE` 指到一份 x86_64 OHOS 的 `libngspice.so`**，
没有它 `Tools > Simulate` 仍走"缺后端"分支。仓库里只有交叉编译脚本、没有现成的 x86_64 产物，
因此本轮按 `scripts/ohos/build-ngspice.sh` 在本机重建了共享库并打出 `F86B2C6E…`。

构建脚本在 Windows + msys 下需要三处环境适配（未改动仓库脚本，细节见运行日志 §2）：

1. msys 安装缺 `/bin`，补 junction 与 `sh.exe`；
2. DevEco SDK 路径含空格、其 clang 包装脚本 `exec $SOURCE/clang` 未加引号，改用无空格的 SDK 镜像；
3. `config.status libtool` 因 msys fork 失败未生成，单独重跑该步骤后再 `make`。

## 3. 流程与证据

| 步骤 | 结果 | 证据 |
|---|---|---|
| 用启动参数打开包内 `rc-lowpass.xsch`（未修改） | 标题 `rc-lowpass.xsch`；`R1 = 1k`、`C1 = 1u`、`PW = 20m / V1 = 0 / V2 = 5 / per = 40m`、`Sim1 tstep = 10u tstop = 7m` 正确显示 | [打开结果](evidence/c-d9/d9-01-rc-opened.png) |
| `Tools > Simulate` | 状态条提示 `Simulation completed. Use Tools > Open Simulation to view the result.` | [完成提示](evidence/c-d9/d9-02-simulation-completed.png) |
| `Tools > View circuit simulation` | 打开 `result.raw`：`v(in)` 在 1 ms 阶跃到 5 V，`v(out)` 一阶上升趋于 5 V | [波形](evidence/c-d9/d9-03-waveform.png) |
| `Tools > Show circuit netlist` | `RR1 in out 1k …`、`VV1 in 0 DC 5 AC 5 PULSE( 0 5 1m 1u 1u 20m 40m )`、`save out in`、`.tran 10u 7m 0 10u`、`.end` | [网表](evidence/c-d9/d9-09-netlist.png) |
| `Tools > Show simulation log` | `ngspice-47 shared library`；`No. of Data Rows : 719`；写出 `…/run-DBJPyo/result.raw` | [日志](evidence/c-d9/d9-10-simulation-log.png) |

## 4. 五点读数

`result.raw` 所在运行目录为 `drwx------`（`QTemporaryDir` 默认 0700，属应用 uid），`hdc shell` 与 `hdc file recv`
都拿不到，无法直接解析 RAW。读数改在应用波形视图内完成：`Zoom area` 放大到目标时刻附近 → 用两次点击的
状态栏坐标标定当前视图 → 在目标时刻的像素列上定位曲线像素 → 点击该像素读取数据坐标。

放大后电压分辨率约 `3.3e-5 ~ 8.6e-5 V/px`，时刻分辨率约 `28 ~ 45 ns/px`；取曲线中心 ±1 px 的误差约 ±0.1 mV。

| 检查点 | 目标时刻 | 读数时刻 | 读数 | 期望 | 偏差 | 容差 | 结果 | 截图 |
|---|---|---|---|---|---|---|---|---|
| 1 | 0.0005 s | 0.000486825 s | 0.0000265 V | 0 V | 0.0000265 | 0.003 | 通过 | [0.5 ms](evidence/c-d9/d9-04-cp-0p5ms.png) |
| 2 | 0.002003 s | 0.00200301 s | 3.16544 V | 3.165195 V | 0.000245 | 0.01 | 通过 | [2.003 ms](evidence/c-d9/d9-05-cp-2p003ms.png) |
| 3 | 0.004003 s | 0.00400298 s | 4.7518 V | 4.751686 V | 0.000114 | 0.01 | 通过 | [4.003 ms](evidence/c-d9/d9-06-cp-4p003ms.png) |
| 4 | 0.006003 s | 0.00600299 s | 4.9664 V | 4.966394 V | 0.000006 | 0.01 | 通过 | [6.003 ms](evidence/c-d9/d9-07-cp-6p003ms.png) |
| 5 | 0.007 s | 0.00699996 s | 4.9876 V | 4.9876 V | 0.000000 | 0.01 | 通过 | [7 ms](evidence/c-d9/d9-08-cp-7ms.png) |

第 1 点读数是曲线在零线上的像素量化值（26.5 µV），不是 RAW 里的采样值。

## 5. 结论边界

- **数值来源是波形读数，不是 RAW 解析**。运行目录 0700 使 shell 无法取回 `result.raw`，因此这里的偏差与 B 的
  "RAW 逐点比对（3 mV 口径）"不同源；两者结论一致（719 点、五点均在容差内），但不能互相替代。
- **本包是 C 自建调试包，不是组长 D9 的统一 Alpha 包**。Alpha 包到位后需在其上复跑同一流程。
- 日志中的 `singular matrix: check node 4` 等告警来自网表里未被使用的 `CMOS_XNOR` 子电路定义，仿真正常完成，
  不影响读数；这一点与桌面基线表现一致。
- 本轮未覆盖 C5（整流仿真）、C6（仿真失败恢复），按计划分别在 D10、D11 处理。

## 6. 本次归档

| 文件 | 用途 |
|---|---|
| `docs/MEMBER_C_D9_RC_FLOW.md` | 本记录 |
| `docs/evidence/c-d9/d9-rc-flow-run.log` | 包信息、构建适配、步骤与五点读数过程 |
| `docs/evidence/c-d9/d9-01-rc-opened.png` | 打开包内 RC 样例 |
| `docs/evidence/c-d9/d9-02-simulation-completed.png` | 仿真完成提示 |
| `docs/evidence/c-d9/d9-03-waveform.png` | `result.raw` 波形全貌 |
| `docs/evidence/c-d9/d9-04-cp-0p5ms.png` | 0.5 ms 读数 |
| `docs/evidence/c-d9/d9-05-cp-2p003ms.png` | 2.003 ms 读数 |
| `docs/evidence/c-d9/d9-06-cp-4p003ms.png` | 4.003 ms 读数 |
| `docs/evidence/c-d9/d9-07-cp-6p003ms.png` | 6.003 ms 读数 |
| `docs/evidence/c-d9/d9-08-cp-7ms.png` | 7 ms 读数 |
| `docs/evidence/c-d9/d9-09-netlist.png` | 应用生成的网表 |
| `docs/evidence/c-d9/d9-10-simulation-log.png` | ngspice 日志（719 行） |
