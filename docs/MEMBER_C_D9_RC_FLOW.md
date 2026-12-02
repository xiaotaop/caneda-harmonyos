# 成员 C · D9 完整 RC 流程验证

- 日期：2026-12-02（复审后复测，同日）
- 分支：`feature/c-d9-rc-flow`
- 计划项：D9「验证完整 RC 流程」
- 结论：**通过**。在与成员 B 的 ngspice 集成（PR #28）及 RAW 导出（PR #34）合流后的统一主干上重建 HAP，模拟器内完成「打开包内未修改的 RC 样例 → 生成网表 → 跑仿真 → 波形显示 → RAW 取回 → 五点核对」，五个检查点全部在 `expected.json` 容差内。

## 1. 环境与产物

| 项目 | 值 |
|---|---|
| 设备 | DevEco Studio 模拟器 `127.0.0.1:5555`，HarmonyOS 7.0.0.107 / API 26 / x86_64 / 2in1 |
| 被测 HAP | `entry-default-unsigned.hap`，41,479,908 字节，SHA-256 `03B9616EF3F44EF0C2F1E8B1B062722013E09705A841EEA17FCFF62FD85B8BFE` |
| 源码提交 | `29f3a426`（`main`，含 #34「导出波形 RAW 并更新仿真提示」与 #28 的 ngspice 集成） |
| ngspice | 47，x86_64 OHOS 共享库，8,637,272 字节，SHA-256 `AF8D07F39F9E0AD4CB13B25D508A93A271B33AE4B8C9A1D44316ADE71B0BE120` |
| 构建 | `platform/harmonyos/build_caneda_hap.ps1 -NgspiceStage <stage>`；Qt for HarmonyOS 5.15.16 + Qwt 6.1.6 |
| 安装 | `bm uninstall` + `hdc install -r`（干净安装），`updateTime=1796203120014` |
| 进程 | PID `3275` |
| 样例 | 包内 `resfile/share/caneda/samples/rc-lowpass/rc-lowpass.xsch`，与仓库样例逐字节一致（SHA-256 `240e0acb…`，无 `XNOR`） |

首轮提交的包 `F86B2C6E…`（41,469,876 字节，源码 `95ffd45d`，不含 #34）**已被本包替代**：该轮网表被误插入的库元件污染、
读数截图与表格错位，问题与根因见 §6，其结论不再引用。

包内库与链接关系：

```
entry/libs/x86_64/libcaneda.so   → NEEDED libngspice.so（含 ngSpice_Init 等引用）
entry/libs/x86_64/libngspice.so  → SONAME libngspice.so，NEEDED 仅 libc++_shared.so、libc.so
```

## 2. 为什么要自己出这一份包

`Tools > Simulate` 依赖 `CANEDA_EMBEDDED_NGSPICE` 与编译期 `-DCANEDA_NGSPICE_STAGE`，仓库里没有现成的
x86_64 OHOS `libngspice.so`。本轮按 `scripts/ohos/build-ngspice.sh` 重建共享库后打包；
脚本导出的 `ngSpice_Init`、`ngSpice_Circ`、`ngSpice_Command`、`ngSpice_CurPlot`、`ngGet_Vec_Info`、`ngSpice_Reset` 已逐项核对。

构建机（Windows + msys）需要三处适配，均未改动仓库脚本：msys 缺 `/bin`；DevEco SDK 路径含空格且其 clang
包装脚本 `exec $SOURCE/clang` 未加引号；`config.status libtool` 因 msys fork 失败未生成。细节见运行日志 §1。

## 3. 流程与证据

| 步骤 | 结果 | 证据 |
|---|---|---|
| 用启动参数打开包内 `rc-lowpass.xsch`（未修改） | `R1 = 1k`、`C1 = 1u`、`PW = 20m / V1 = 0 / V2 = 5 / per = 40m`、`Sim1 tstep = 10u tstop = 7m` | [样例](evidence/c-d9/d9-01-sample-opened.png) |
| `Tools > Simulate` | 状态条：`Simulation completed. Use Tools > View circuit simulation to view the result.` | 同上 |
| `Tools > View circuit simulation` | `result.raw` 波形：`v(in)` 1 ms 阶跃 5 V，`v(out)` 一阶上升趋于 5 V | [波形](evidence/c-d9/d9-02-waveform.png) |
| `Tools > Show circuit netlist` → `Save as to App Storage...` | `input.net`（353 字节）：只有 `CC1/RR1/VV1`、`.model C C`、`.save out in`、`.tran 10u 7m 0 10u`、`.end`，**无跨页/子电路实例** | [网表](evidence/c-d9/d9-03-netlist.png) · [归档](evidence/c-d9/d9b-input.net) |
| `Tools > Show simulation log` → `Save as to App Storage...` | `simulation.log`（957 字节）：ngspice-47、`No. of Data Rows : 719`，无 `singular matrix` 告警 | [日志](evidence/c-d9/d9-04-simulation-log.png) · [归档](evidence/c-d9/d9b-simulation.log) |
| 波形标签 `File > Save as to App Storage...` | `result.raw` 复制到私有目录根（53,379 字节），`hdc file recv` 取回 | [另存对话框](evidence/c-d9/d9-05-raw-save-dialog.png) · [取回记录](evidence/c-d9/d9-files-listing.txt) |

本轮所有点击只落在菜单、标签与对话框上，不在画布或元件树点击。

## 4. 五点核对（基于取回的 RAW）

`result.raw`：ASCII 瞬态，`Plotname: Transient Analysis`，变量 `time, v(in), v(out)`，719 点，`t ∈ [0, 0.007] s`。
按 `expected.json` 取最近采样点：

| 检查点 | 目标时刻 | 采样时刻 | 实测 | 期望 | 偏差 | 容差 | 结果 |
|---|---|---|---|---|---|---|---|
| 1 | 0.0005 s | 0.000503 s | 0.000000 V | 0 V | 0.000000 | 0.003 | 通过 |
| 2 | 0.002003 s | 0.002003 s | 3.164797 V | 3.165195 V | 0.000398 | 0.01 | 通过 |
| 3 | 0.004003 s | 0.004003 s | 4.751636 V | 4.751686 V | 0.000050 | 0.01 | 通过 |
| 4 | 0.006003 s | 0.006003 s | 4.966388 V | 4.966394 V | 0.000006 | 0.01 | 通过 |
| 5 | 0.007 s | 0.007 s | 4.987601 V | 4.9876 V | 0.000001 | 0.01 | 通过 |

最大偏差 0.000398 V，与桌面基线 `docs/evidence/b-d5/desktop-fixed.raw.gz` 的同一组偏差完全一致，
说明包内 ngspice 与桌面 ngspice-47 对同一网表给出相同结果。检查脚本输出：[d9b-raw-check.log](evidence/c-d9/d9b-raw-check.log)。

校验脚本在比较电压之前先核对数据完整性：解析出的点数必须等于头部 `No. Points`，且每个检查点必须落在采样区间
`[t_first, t_last]` 内、最近采样点距目标不超过 10.1 µs；任一条件不满足即报错并以非零退出，不会用远处的采样点顶替。
负例：把归档 RAW 的最后一个完整采样点（7 ms）删掉、头部仍写 719，脚本报
`point count mismatch: header says 719, file has 718` 并退出 1，见
[d9b-raw-check-truncated.log](evidence/c-d9/d9b-raw-check-truncated.log)（所用文件
[d9b-result-truncated.raw.gz](evidence/c-d9/d9b-result-truncated.raw.gz)）。

## 5. 边界

- 本包源码为 `main` `29f3a426`（含 #34），**仍不是组长 D9 的统一 Alpha 包**；Alpha 包到位后需在其上复跑本流程。
- 数值只来自取回的 RAW，不再使用首轮的波形坐标读数；`expected.json` 的整流部分本轮未涉及。
- 首轮 D9-a 的 `XX1 1 2 3 4 5 CMOS_XNOR` 是操作误插入的库元件（见 §6），不能作为样例内容或应用缺陷记录。
- C5（整流仿真）、C6（仿真失败恢复）按计划分别在 D10、D11 处理。

## 6. 首轮问题与根因（D9-a，已作废）

1. **网表多出 `XX1 … CMOS_XNOR`**：包内样例与仓库样例逐字节一致且不含 `XNOR`；首轮为展开菜单在画布上点过两下，
   其中一次落在左侧元件树的 CMOS 组上（截图里 `XNOR` 处于选中态，见
   [首轮误选](evidence/c-d9/d9-06-first-run-stray-selection.png)），另一次画布点击把该元件插入了当前原理图，
   五个未连接引脚被编号为 1–5，于是网表出现 `XX1` 与未使用的子电路定义，日志出现 `singular matrix` 告警。
2. **截图与表格错位**：首轮五张截图取在缩放完成后、光标尚未落到目标点之前，状态栏显示的是当时的指针坐标
   （如 `0.00204906 s / 3.10173 V`），不是表格记录的最终读数。

本轮用干净流程重跑并改为 RAW 核对后，以上两点都不再存在。

## 7. 本次归档

| 文件 | 用途 |
|---|---|
| `docs/MEMBER_C_D9_RC_FLOW.md` | 本记录 |
| `docs/evidence/c-d9/d9-rc-flow-run.log` | 两份包的源码提交/哈希、复测步骤、RAW 核对输出 |
| `docs/evidence/c-d9/d9b-result.raw.gz` | 本轮 `result.raw`（压缩前 53,379 字节） |
| `docs/evidence/c-d9/d9b-input.net` | 本轮应用生成的网表 |
| `docs/evidence/c-d9/d9b-simulation.log` | 本轮 ngspice 日志（719 行） |
| `docs/evidence/c-d9/d9b-raw-check.log` | 五点核对输出（完整 RAW） |
| `docs/evidence/c-d9/d9b-result-truncated.raw.gz` | 负例：删掉最后一个完整采样点的 RAW |
| `docs/evidence/c-d9/d9b-raw-check-truncated.log` | 负例输出（点数不足，退出 1） |
| `docs/evidence/c-d9/d9-files-listing.txt` | 私有目录列表、取回记录与文件哈希 |
| `docs/evidence/c-d9/d9-01-sample-opened.png` | 包内样例打开（含完成提示） |
| `docs/evidence/c-d9/d9-02-waveform.png` | `result.raw` 波形 |
| `docs/evidence/c-d9/d9-03-netlist.png` | 应用生成的网表 |
| `docs/evidence/c-d9/d9-04-simulation-log.png` | ngspice 日志 |
| `docs/evidence/c-d9/d9-05-raw-save-dialog.png` | RAW 另存到应用存储 |
| `docs/evidence/c-d9/d9-06-first-run-stray-selection.png` | 首轮误选 XNOR 的现场（说明问题来源） |
