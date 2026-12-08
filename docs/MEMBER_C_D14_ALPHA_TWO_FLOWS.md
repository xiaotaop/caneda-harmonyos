# 成员 C · D14 同一 Alpha 包跑两套端到端流程

- 日期：2026-12-07
- 分支：`feature/c-d14-alpha-two-flows`
- 计划项：D14「用同一 Alpha 包跑两套端到端流程」
- 结论：**D14 Alpha 包复现了此前 D9-b 和 D10 的样例数值**。在同一个 Alpha 包上完成 RC 低通与二极管整流两套端到端流程（打开包内样例 → 生成网表 → 包内 ngspice 仿真 → 波形显示 → RAW 另存取回 → 数值核对），RC 五点与整流三点全部在容差内，点数、最大偏差与纹波均与此前一致。
- **本轮证据只覆盖两个正常仿真流程**：源码虽已包含 #39（快速插入焦点）与 #40（仿真中断残留波形），但这两项**仍待专项复测**，本轮不作结论。

## 1. 为什么必须重跑

此前两套流程分别在不同包上验证：RC 在 D9-b 包 `03B9616E…`，整流在 D10 包 `A2431C30…`。D14 的要求是**同一个包**跑两套，因此本轮重新构建并重跑。

同时，组长 D13 的资料缺口记录要求正式候选包补跑主干上已合入的两处代码修复，本轮的包已包含：

| PR | 内容 | 本轮包是否包含 |
|---|---|---|
| #39 | 成员 A 修复 D10 快速插入的焦点与快捷键 | 是（`src/mainwindow.cpp` 的 `quickInsert` 在构建基线 `0a0df52c` 内） |
| #40 | 拒绝中断后残留的部分波形 | 是（`src/ngspicesimulation.cpp:28-29` 含 `simulation(s) aborted` 检查） |

## 2. 环境与产物

| 项目 | 值 |
|---|---|
| 源码提交 | `0a0df52c`（**成员 C 的 D14 Alpha 构建基线**，含 #39、#40、#42、#44、#45、#46、#47） |
| 发布冻结基线 | `release/harmony-first` 的 `c1f8217c`（**D15 发布冻结基线**，见 #51）；`0a0df52c` 不是发布冻结基线，后续出包以 `c1f8217c` 为准 |
| 被测 HAP | `entry-default-unsigned.hap`，41,484,372 字节，SHA-256 `C3F7C734C8223C5F5A5DB698BDD5FAE97E1485381C5F9693C2FF16823BDD0E6E` |
| 构建 | `platform/harmonyos/build_caneda_hap.ps1 -NgspiceStage <stage>`；Qt for HarmonyOS 5.15.16 + Qwt 6.1.6 + ngspice 47（x86_64 OHOS） |
| 设备 | DevEco Studio 模拟器 `127.0.0.1:5557`，HarmonyOS 7.0.0.107 / API 26 / x86_64 / 2in1 |
| 安装 | `bm uninstall` + `hdc install -r`（干净安装），`updateTime=1796612563052`（11:02:44） |
| 进程 | RC 流程 PID 4372；整流流程 PID 6399（两次流程各自重启进程，包体未变） |
| 安装与运行证据 | [d14-install-and-runtime.log](evidence/c-d14/d14-install-and-runtime.log)：安装输出、设备侧 `bm dump`（`updateTime=1796612563052`、`hapPath`）、两次启动的 PID 与启动参数、两个运行目录、RAW 头部时间戳，以及设备上整流 `result.raw` 与归档副本的逐字节一致性 |

包内构成：15 个 `libs/x86_64/*.so`（含 `libngspice.so` 7,305,520 字节、`libcaneda.so` 2,536,736 字节）、`resfile/share/caneda/samples/` 下两套样例与 `expected.json`、Caneda 与 ngspice 的许可证文本。**不含 `testcases/`**（本轮只跑两套端到端流程，未重跑损坏文件用例）。

## 3. 流程一：RC 低通（rc-lowpass）

| 步骤 | 结果 | 证据 |
|---|---|---|
| 启动参数打开包内 `rc-lowpass.xsch` | 标题 `rc-lowpass.xsch`，`R1 = 1k`、`C1 = 1u`、`PW = 20m / V1 = 0 / V2 = 5 / per = 40m`、`Sim1 tstep = 10u tstop = 7m` | [打开](evidence/c-d14/d14-01-rc-opened.png) |
| `Tools > Simulate` | 状态条：`Simulation completed. Use Tools > View circuit simulation to view the result.` | [完成提示](evidence/c-d14/d14-02-rc-simulated.png) |
| `Tools > View circuit simulation` | `result.raw` 波形：`v(in)` 1 ms 阶跃 5 V，`v(out)` 一阶上升 | [波形](evidence/c-d14/d14-03-rc-waveform.png) |
| 波形标签 `File > Save as to App Storage...` | `…/files/result.raw`，53,379 字节，`hdc file recv` 取回 | [RAW](evidence/c-d14/d14-rc.raw.gz) |

五点核对（`tests/files/check_raw_checkpoints.py`，最近采样点）：

| 检查点 | 采样时刻 | 实测 | 期望 | 偏差 | 容差 | 结果 |
|---|---|---|---|---|---|---|
| 0.5 ms | 0.000503 s | 0.000000 V | 0 V | 0.000000 | 0.003 | PASS |
| 2.003 ms | 0.002003 s | 3.164797 V | 3.165195 V | 0.000398 | 0.01 | PASS |
| 4.003 ms | 0.004003 s | 4.751636 V | 4.751686 V | 0.000050 | 0.01 | PASS |
| 6.003 ms | 0.006003 s | 4.966388 V | 4.966394 V | 0.000006 | 0.01 | PASS |
| 7.0 ms | 0.007000 s | 4.987601 V | 4.9876 V | 0.000001 | 0.01 | PASS |

**5/5 通过，最大偏差 0.000398 V**，719 点，与桌面基线 `b-d5/desktop-fixed.raw.gz` 同组偏差一致。

## 4. 流程二：二极管整流（diode-rectifier，同一包）

| 步骤 | 结果 | 证据 |
|---|---|---|
| 启动参数打开包内 `diode-rectifier.xsch` | 标题 `diode-rectifier.xsch`，`V1`（`Va = 10`、`freq = 50`）、`D1`、`R1 = 1k`、`C1 = 470u`、`Sim1 tstep = 10u tstop = 60m` | [打开](evidence/c-d14/d14-04-diode-opened.png) |
| `Tools > Simulate` | 状态条：`Simulation completed. Use Tools > View circuit simulation to view the result.` | [完成提示](evidence/c-d14/d14-05-diode-simulated.png) |
| `Tools > View circuit simulation` | 0–60 ms 波形，`v(in)` 10 V 峰值正弦、`v(out)` 平滑直流 | [波形](evidence/c-d14/d14-06-diode-waveform.png) |
| 波形标签 `File > Save as to App Storage...` | 覆盖流程一留下的同名 `result.raw`，写出 452,775 字节并取回 | [RAW](evidence/c-d14/d14-diode.raw.gz) |

三点核对：

| 检查点 | 采样时刻 | 实测 | 期望 | 偏差 | 容差 | 结果 |
|---|---|---|---|---|---|---|
| 30 ms | 0.030003 s | 9.158440 V | 9.0645 V | 0.093940 | 0.3 | PASS |
| 40 ms | 0.040003 s | 8.965638 V | 8.8884 V | 0.077238 | 0.3 | PASS |
| 50 ms | 0.050003 s | 9.158440 V | 9.0645 V | 0.093940 | 0.3 | PASS |

**3/3 通过，最大偏差 0.093940 V**，6008 点。

纹波（稳态窗口 `t ∈ [40, 60] ms`，2001 点）：

- `max v(out) = 9.249499 V`（t = 45.2728 ms）
- `min v(out) = 8.888411 V`（t = 44.0928 ms）
- **峰峰值 = 0.361087 V**，与样例说明的约 0.36 V 一致

两次核对输出合并归档在 [d14-alpha-two-flows.log](evidence/c-d14/d14-alpha-two-flows.log)。

## 5. 与此前结果的对照

| 项 | D9-b / D10（不同包） | D14（同一包） | 一致性 |
|---|---|---|---|
| RC 点数 | 719 | 719 | 相同 |
| RC 最大偏差 | 0.000398 V | 0.000398 V | 相同 |
| 整流点数 | 6008 | 6008 | 相同 |
| 整流最大偏差 | 0.093940 V | 0.093940 V | 相同 |
| 整流纹波 | 0.361087 V | 0.361087 V | 相同 |

两套流程在同一个包上复现了此前分别在 D9-b、D10 上得到的全部数值。**结论收窄为「D14 Alpha 包复现了此前 D9-b 和 D10 的样例数值」**，不扩展为对 #39 / #40 或其他交互的通过结论——本轮证据只覆盖两个正常仿真流程。

## 6. 结论边界

- **本轮只跑两套端到端流程**，未重跑 B1–B7 损坏文件用例（包内不含 `testcases/`），也未重跑 A6/A7/A8 保存相关用例。
- **#39 快速插入焦点与 #40 仿真中断残留波形仍待专项复测**：本轮源码已包含这两处修复，但证据只覆盖两个正常仿真流程，未触发快速插入或仿真中断路径，因此不对这两项作通过结论。
- **C5 的纹波判定仍待组长确认基准与容差**：本轮提供测量值 0.361087 V，与样例说明一致，但验收表里纹波项的判定基准未确定，因此 C5 状态不变（部分通过）。
- **本包是成员 C 自建的调试包**，不是组长最终签名包；D11 签名演练 APP（`D49BEEBB…`）由组长构建留证，未经成员 C 独立复核。
- **基线区分**：**`0a0df52c` 是成员 C 的 D14 Alpha 构建基线**（不是发布冻结基线）；**D15 发布冻结基线为 `release/harmony-first` 的 `c1f8217c`**（见 #51），后续出包请以该提交为准。
- **两套流程之间重启了进程**（PID 4372 → 6399），包体未变；这是为了用启动参数打开第二个样例，不是包替换。
- 整流的预期值仍只有 ngspice-47 单一来源（D6 记录的同源验证问题未解决）。

## 7. 本次归档

| 文件 | 用途 |
|---|---|
| `docs/MEMBER_C_D14_ALPHA_TWO_FLOWS.md` | 本记录 |
| `docs/evidence/c-d14/d14-alpha-two-flows.log` | 两套流程的核对输出与纹波计算 |
| `docs/evidence/c-d14/d14-install-and-runtime.log` | 安装成功、设备侧包信息、两次启动记录、运行目录与 RAW 一致性核对 |
| `docs/evidence/c-d14/d14-rc.raw.gz` | RC `result.raw`（压缩前 53,379 字节） |
| `docs/evidence/c-d14/d14-diode.raw.gz` | 整流 `result.raw`（压缩前 452,775 字节） |
| `docs/evidence/c-d14/d14-01-rc-opened.png` | RC 样例打开 |
| `docs/evidence/c-d14/d14-02-rc-simulated.png` | RC 仿真完成 |
| `docs/evidence/c-d14/d14-03-rc-waveform.png` | RC 波形 |
| `docs/evidence/c-d14/d14-04-diode-opened.png` | 整流样例打开 |
| `docs/evidence/c-d14/d14-05-diode-simulated.png` | 整流仿真完成 |
| `docs/evidence/c-d14/d14-06-diode-waveform.png` | 整流波形 |
