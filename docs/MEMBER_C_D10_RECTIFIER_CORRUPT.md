# 成员 C · D10 整流样例与损坏文件用例

- 日期：2026-12-03
- 分支：`feature/c-d10-rectifier-corrupt`
- 计划项：D10「跑整流样例及损坏文件用例」
- 结论：**整流样例打开通过；整流仿真三点电压通过、纹波项待定基准；七个损坏文件用例在当前包上重跑通过/保持既有边界**（B7 由「部分通过」改判通过）。

## 1. 环境与产物

| 项目 | 值 |
|---|---|
| 设备 | DevEco Studio 模拟器 `127.0.0.1:5557`（本轮实例端口为 5557），HarmonyOS 7.0.0.107 / API 26 / x86_64 / 2in1 |
| 源码提交 | `29f3a426`（`main`，含 #34 的 RAW 导出） |
| 被测 HAP | `caneda-d10-testcases.hap`，41,483,746 字节，SHA-256 `A2431C30CD2944D01BE771A219624E58851D37A9A994C5BE1BB9640C07DAB32` |
| 与 D9-b 的关系 | 在 D9-b 包 `03B9616E…` 基础上**仅追加** `resources/resfile/share/caneda/testcases/` 下 7 个负例文件后重打包；`libs/x86_64/libcaneda.so` 与 D9-b 逐字节相同（SHA-256 一致），库与代码未改 |
| ngspice | 同 D9-b：ngspice 47 x86_64 OHOS（`AF8D07F3…`） |
| 安装 | `bm uninstall` + `hdc install -r`，`updateTime=1796259914494`（09:05:13） |

负例文件来自 `tests/files/corrupt/`，逐字节写入包内 `testcases/`，因此本轮七个用例的输入就是仓库归档的那一份。

## 2. C4 · 整流样例打开

启动参数指向包内 `resfile/share/caneda/samples/diode-rectifier/diode-rectifier.xsch`，打开后 5 个元件与连线均显示：

- `V1` 正弦源：`Va = 10`、`freq = 50`
- `D1` 二极管
- `R1 = 1k`
- `C1 = 470u`
- `Sim1`：`tstep = 10u`、`tstop = 60m`

另有 `in` / `out` 网络标号与地符号。[打开结果](evidence/c-d10/d10-01-diode-opened.png)

## 3. C5 · 整流样例仿真

`Tools > Simulate` 完成（[完成提示](evidence/c-d10/d10-02-simulation-completed.png)），`View circuit simulation` 显示 `v(in)` 10 V 峰值正弦与 `v(out)` 平滑后的直流（[波形](evidence/c-d10/d10-03-waveform.png)）。同一次运行产物：

| 产物 | 大小 | 说明 |
|---|---|---|
| `input.net` | 418 字节 | `CC1 out 0 470u`、`RR1 out 0 1k`、`DD1 in out D`、`VV1 in 0 DC 10 AC 10 0 SIN( 0 10 50 0 0 )`、`.model C/D`、`.save out in`、`.tran 10u 60m 0 10u`、`.end` |
| `simulation.log` | 958 字节 | ngspice-47，`No. of Data Rows : 6008` |
| `result.raw` | 452,775 字节 | ASCII，`time / v(in) / v(out)`，6008 点，`t ∈ [0, 0.06] s` |

波形标签 `File > Save as to App Storage...` 另存 RAW 后 `hdc file recv` 取回（[另存对话框](evidence/c-d10/d10-04-raw-save-dialog.png)，[网表](evidence/c-d10/d10-05-netlist.png)）。

### 3.1 三点电压（容差 0.3 V）

| 时刻 | 采样时刻 | 实测 | 期望 | 偏差 | 结果 |
|---|---|---|---|---|---|
| 30 ms | 0.030003 s | 9.158440 V | 9.0645 V | 0.093940 | PASS |
| 40 ms | 0.040003 s | 8.965638 V | 8.8884 V | 0.077238 | PASS |
| 50 ms | 0.050003 s | 9.158440 V | 9.0645 V | 0.093940 | PASS |

3/3 通过，最大偏差 0.093940 V，与 D5 桌面基线一致。检查输出：[d10-check.log](evidence/c-d10/d10-check.log)。

### 3.2 纹波（基准待确认）

稳态窗口 `t ∈ [40, 60] ms`（一个完整 50 Hz 周期）内 2001 个采样点：

- `max v(out) = 9.249499 V`（t = 45.2728 ms）
- `min v(out) = 8.888411 V`（t = 44.0928 ms）
- **峰峰值 = 0.361087 V**

这个值与 `expected.json` 里「约 0.36 V 峰峰」的描述一致。纹波判定的**基准与容差在验收表里仍标为待确认**，本轮只提供测量值，C5 因此记**部分通过**：三点电压已通过，纹波项等组长确认基准后即可判定。

## 4. B1–B7 · 损坏文件用例（当前包重跑）

七个负例都用启动参数指向包内 `testcases/` 打开，每次启动后进程均存活（`app_processes=1`）。四个解析类用例的弹窗文本相同，逐个用例的路径绑定见
[启动路径对照日志](evidence/c-d10/d10-b-correlation.log)（`QAbilityStage::onAcceptWant` 的 `io.qt.appArgsJson`）。

| 用例 | 步骤 | 结果 | 状态 | 证据 |
|---|---|---|---|---|
| B1 空文件 | `empty.xsch` | 弹窗 `Premature end of document.`，关闭后应用存活 | 通过 | [弹窗](evidence/c-d10/d10-b1-empty.png) |
| B2 截断 XML | `truncated.xsch` | 同一提示 `Premature end of document.`；与 B1 截图逐字节相同，故只保留一张，路径绑定见对照日志 | 通过 | [对照日志](evidence/c-d10/d10-b-correlation.log) |
| B3 非法根元素 | `wrong-root.xsch` | `Not a caneda file or probably malformatted file` | 通过 | [弹窗](evidence/c-d10/d10-b3-wrong-root.png) |
| B4 版本过高 | `future-version.xsch` | 走同一 else 分支（`fileformats.cpp:276-307` 的 `checkVersion` 失败即 raiseError），提示与 B3 相同；实际打开的路径由对照日志唯一绑定 | 通过 | [对照日志](evidence/c-d10/d10-b-correlation.log) |
| B5 未知元件 | `unknown-component.xsch` | 工程打开，`NoSuchPart` 被跳过，`V1/C1/Sim1` 与连线正常 | 通过 | [打开结果](evidence/c-d10/d10-b5-unknown-component.png) |
| B6 缺库符号 | `missing-library.xsch` | 工程打开，缺失的 `Voltage Source Pulse` 被跳过，`R1/C1/Sim1` 正常；界面仍无提示（C-D4-02 未修） | 部分通过 | [打开结果](evidence/c-d10/d10-b6-missing-library.png) |
| B7 悬空连线 | `dangling-wire.xsch` | 工程打开且悬空线段可见；`Tools > Simulate` 完成，网表只有 `CC1/RR1/VV1`，悬空线段未生成节点 | **通过**（原为部分通过） | [打开](evidence/c-d10/d10-b7-dangling-wire.png) · [仿真完成](evidence/c-d10/d10-b7-simulated.png) · [网表](evidence/c-d10/d10-b7-netlist.png) |

B7 的关键变化：D4 时本包没有仿真后端，仿真在网表生成前被 `Missing simulator backend...` 拦截；本轮 HAP 带包内 ngspice，悬空连线用例可以完整走到网表与仿真，网表中没有悬空节点，符合预期。

## 5. 结论边界

- **C5 纹波项**：测量值 0.361087 V 与样例说明的 0.36 V 一致，但"纹波基准与容差"仍待组长确认，因此 C5 记部分通过。
- **B6** 仍是"库缺失只写日志、界面无提示"的既有缺陷（C-D4-02），本轮重跑未修复，仍记部分通过。
- B1/B2、B3/B4 的弹窗文本相同、截图逐字节一致；文档只保留一张并配合启动路径对照日志区分，避免再用重复截图当独立证据。
- 本轮 HAP 是在 D9-b 基础上追加负例资源的调试包（库与代码未改），**不是组长 D9 的统一 Alpha 包**；Alpha 包到位后需复跑本流程。

## 6. 本次归档

| 文件 | 用途 |
|---|---|
| `docs/MEMBER_C_D10_RECTIFIER_CORRUPT.md` | 本记录 |
| `docs/evidence/c-d10/d10-01-diode-opened.png` | 整流样例打开 |
| `docs/evidence/c-d10/d10-02-simulation-completed.png` | 仿真完成提示 |
| `docs/evidence/c-d10/d10-03-waveform.png` | 整流波形 |
| `docs/evidence/c-d10/d10-04-raw-save-dialog.png` | RAW 另存 |
| `docs/evidence/c-d10/d10-05-netlist.png` | 应用生成的整流网表 |
| `docs/evidence/c-d10/d10-diode.raw.gz` | 本轮 `result.raw`（压缩前 452,775 字节） |
| `docs/evidence/c-d10/d10-input.net` | 本轮网表 |
| `docs/evidence/c-d10/d10-simulation.log` | 本轮 ngspice 日志（6008 行） |
| `docs/evidence/c-d10/d10-check.log` | 三点核对与纹波计算输出 |
| `docs/evidence/c-d10/d10-b-correlation.log` | B1–B7 每次启动的路径绑定 |
| `docs/evidence/c-d10/d10-b1-empty.png` / `d10-b3-wrong-root.png` | 两类 XML 解析错误提示 |
| `docs/evidence/c-d10/d10-b5-unknown-component.png` | 未知元件跳过 |
| `docs/evidence/c-d10/d10-b6-missing-library.png` | 缺库符号跳过 |
| `docs/evidence/c-d10/d10-b7-dangling-wire.png` / `d10-b7-simulated.png` / `d10-b7-netlist.png` | 悬空连线打开、仿真与网表 |
