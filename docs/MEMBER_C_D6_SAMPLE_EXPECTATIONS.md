# 成员 C · D6 两个样例的预期结果确认

- 日期：2026-11-29
- 分支：`feature/c-d6-sample-expectations`
- 计划项：D6「确认两个样例的预期结果」
- 结论：两套样例的预期结果已逐一定义并确认，共 **8 个检查点**（RC 5 点、二极管整流 3 点），与 `tests/files/samples/expected.json` 完全一致，可直接作为判定依据。整流另有**一项独立的纹波检查**，本轮只固化测量方法（稳态完整周期内 `Vmax − Vmin`），基准与容差待确认，因此 C5 的纹波项仍为`待验`。RC 的期望值有独立来源（闭式解 + 成员 B 三份 RAW 交叉验证）；**整流的期望值目前只有 ngspice-47 单一来源**，属同源验证，独立来源待补。本轮只做文档确认，未重跑仿真。

## 1. 环境与输入

| 项目 | 值 |
|---|---|
| 桌面系统 | Windows 11 10.0.26300 |
| Python | 3.13.11 |
| ngspice | ngspice-47（D5 回归所用版本） |
| 预期值文件 | `tests/files/samples/expected.json` |
| 校验脚本 | `tests/files/verify_samples.py` |
| 闭式解对照脚本 | `tests/simulation/check_rc.py` |

输入文件 SHA-256（2026-11-29 复核，与 D5 归档 `docs/evidence/c-d5/samples-sha256.txt` **4/4 逐字一致**）：

| 文件 | SHA-256 |
|---|---|
| `tests/files/samples/rc-lowpass/rc-lowpass.xsch` | `240e0acbf500b01a207f50d85387f7b2d9496743d278d7e14dc1dcfc5f9ef183` |
| `tests/files/samples/diode-rectifier/diode-rectifier.xsch` | `43d8b1fa5f2210d07ed1d53ddf61dfe2da8ec7e8cf9f7a166f39abee80334b5b` |
| `tests/files/samples/expected.json` | `4cfa9373b5e3fbd8fc3c2f08b1a9e0e9a2a909eda704a2fd1b5dd733d52294b9` |
| `tests/files/verify_samples.py` | `abea65dd6acfee4a7331e8276559193afa19148a4a3847ec88e9dcb200034ac5` |

说明：样例与预期值自 2026-11-28 10:11（D5 回归）以来未改动，因此 D5 的实测结论继续有效。复核记录见 [d6-input-hashes.log](evidence/c-d6/d6-input-hashes.log)。

## 2. 预期结果的定义与来源

### 2.1 RC 低通（`rc-lowpass.xsch`）

元件与参数：

| 元件 | 参数 |
|---|---|
| `V1` Voltage Source Pulse | `V1=0`、`V2=5`、`td=1m`、`tr=1u`、`tf=1u`、`PW=20m`、`per=40m` |
| `R1` Resistor | `R=1k` |
| `C1` Capacitor | `C=1u` |
| `Sim1` Transient Simulation | `tstep=10u`、`tstop=7m`、`tstart=0`、`tmax=10u` |

等价网表（与 `tests/simulation/rc-step.cir` 参数一致）：

```
V1 in 0 DC 5 AC 5 0 PULSE(0 5 1m 1u 1u 20m 40m)
R1 in out 1k
C1 out 0 1u
.save v(out)
.tran 10u 7m 0 10u
```

时间常数 **τ = R·C = 1 kΩ × 1 µF = 1 ms**。脉冲在 **t = 1 ms** 才从 0 起跳，上升沿 1 µs，因此检查点是**绝对时刻**。这一点容易被误读：2.003 ms 处期望值只有 3.165195 V 而不是 4.32 V，因为到该时刻只经过了 1.003 ms（≈1τ）。

期望值来自有限上升沿的闭式解，与仿真器无关，实现在 `tests/simulation/check_rc.py:68-83`：

```python
tau, rise, delay = 0.001, 0.000001, 0.001
at_end_of_rise = 5 * (1 + tau / rise * math.expm1(-rise / tau))   # ≈ 0.0025 V
expected = (
    0.0 if time_s < delay else
    5 - (5 - at_end_of_rise) * math.exp(-(time_s - delay - rise) / tau)
)
```

7 ms 时 `v(out) = 4.9876 V`，距 5 V 差约 0.0124 V，说明 7 ms 的仿真窗口已覆盖完整收敛段。

### 2.2 二极管整流（`diode-rectifier.xsch`）

元件与参数：

| 元件 | 参数 |
|---|---|
| `V1` Voltage Source Sinusoidal | `Va=10`（峰值）、`Voff=0`、`freq=50`、`td=0`、`theta=0` |
| `D1` Diode | `model=D`、`area=1.0`，展开为 `.model D D`（无参数，即 ngspice 默认二极管模型） |
| `R1` Resistor | `R=1k` |
| `C1` Capacitor | `C=470u` |
| `Sim1` Transient Simulation | `tstep=10u`、`tstop=60m` |

期望值来源为 **ngspice-47 实测**（`expected.json` 的 `_comment` 明确：该电路的闭式解需要二极管指数模型）。三个检查点相隔 10 ms，而 50 Hz 对应 20 ms 周期，因此 30 ms 与 50 ms 同相（期望值相同，均为 9.0645 V），40 ms 相差半个周（8.8884 V）。

`expected.json` 的描述里还有一条「约 0.36 V 峰峰纹波」。该描述可用一阶估算佐证：半波整流放电时间常数 `R·C = 1 kΩ × 470 µF = 0.47 s`，远大于 20 ms 周期，故

```
ΔV ≈ V_pk / (f · R · C) = 9.0 / (50 × 1000 × 470e-6) ≈ 0.38 V
```

与 0.36 V 在数量级上一致。但三个检查点只采样两个相位，**定位不到纹波极值**（30 ms 与 40 ms 的期望差约 0.176 V，不等于峰峰值；恒定的 9.0 V 输出同样能通过这三点）。因此纹波必须**单列检查**，方法如下——本轮固化方法，基准与容差待确认：

- **窗口**：稳态内的一个完整周期，取 `t ∈ [40, 60] ms`（50 Hz 周期 20 ms，`tstop = 60 ms`，40 ms 后已进入稳态）。
- **测量**：该窗口内的 `max(v(out)) − min(v(out))`。
- **基准**：待用包内波形实测后确认；`expected.json` 的「约 0.36 V」与一阶估算 0.38 V 仅作参考，不作为验收基准。
- **容差**：待确认。

纹波基准与容差未定前，C5 的纹波项保持`待验`，不得用三点电压检查代替。

## 3. 逐检查点对照表

数值取自 `expected.json`，实测取自 D5 归档 `docs/evidence/c-d5/verify-samples.log`（`verify_samples.py` 取**最近实际采样点**）。

| 样例 | 检查点 | 期望 (V) | 容差 (V) | 来源 | D5 实测 (V) | 偏差 (V) | 结果 |
|---|---|---:|---:|---|---:|---:|---|
| rc-lowpass | 0.500 ms | 0.000000 | 0.003 | 闭式解 | 0.000000 | 0.000000 | PASS |
| rc-lowpass | 2.003 ms | 3.165195 | 0.010 | 闭式解 | 3.164797 | 0.000398 | PASS |
| rc-lowpass | 4.003 ms | 4.751686 | 0.010 | 闭式解 | 4.751636 | 0.000050 | PASS |
| rc-lowpass | 6.003 ms | 4.966394 | 0.010 | 闭式解 | 4.966388 | 0.000006 | PASS |
| rc-lowpass | 7.000 ms | 4.987600 | 0.010 | 闭式解 | 4.987601 | 0.000001 | PASS |
| diode-rectifier | 30.000 ms | 9.064500 | 0.300 | ngspice-47 | 9.158440 | 0.093940 | PASS |
| diode-rectifier | 40.000 ms | 8.888400 | 0.300 | ngspice-47 | 8.965638 | 0.077238 | PASS |
| diode-rectifier | 50.000 ms | 9.064500 | 0.300 | ngspice-47 | 9.158440 | 0.093940 | PASS |

- 8 个检查点全部在容差内，命令退出码 0。
- RC 最大偏差 0.000398 V（容差 0.01 V）；整流最大偏差 0.093940 V（容差 0.3 V）。
- RC 网表 719 点、3 变量；整流网表 6008 点、3 变量。

## 4. 独立性与交叉验证

两个样例的预期值证据强度不同，需分开登记：

### 4.1 RC 低通：独立来源，已交叉验证

1. **闭式解独立复算**：`tests/simulation/check_rc.py:68-88` 用同一 τ、上升沿延迟参数重新计算期望值，不依赖 ngspice；该脚本自身按 3 mV 容差判定。
2. **成员 B 的三份 RAW 交叉验证**：`docs/evidence/b-d5/desktop-fixed.raw.gz`、`desktop-schematic.raw.gz`、`arm64-hap.raw.gz`，`trace-comparison.txt` 对每组比较均记录 `719 points, exact time match, max voltage difference 0 V`。B 的结论见 [MEMBER_B_D5.md](MEMBER_B_D5.md)。
3. 因此 RC 的 5 个期望值可由与仿真器无关的方法复现，判定可信。

### 4.2 二极管整流：同源验证，独立来源待补

- 期望值只有 ngspice-47 一个来源（`expected.json` 的 `_comment` 与 [samples/README.md](../tests/files/samples/README.md) 的「数值对照」节均如此说明）。
- 仓库内没有整流样例的固定网表、RAW 归档或闭式解脚本；`docs/evidence/b-d5/` 只包含 RC 的数据，成员 B 未覆盖整流。
- 也就是说期望值与实测值同源于 ngspice 系，0.3 V 容差吸收了本次约 0.094 V 的漂移。**这属于同源验证，不是独立数值对照**，已列入待补验项（需要第二种实现或独立模型求解）。

## 5. 与成员 B 的口径差异

两份结论在同一批数值上出现不同误差，属方法差异，不是矛盾：

| 项目 | 成员 C（`verify_samples.py`） | 成员 B（`check_rc.py` / 固定网表） |
|---|---|---|
| 检查点采样 | 取**最近的实际采样点**（`sample_at`，`verify_samples.py:361-364`） | 对采样**线性插值**到目标时刻（`check_rc.py:76-79`），7 ms 用末点 |
| 容差 | 按 `expected.json`：首点 0.003 V，其余 0.01 V | 统一 3 mV |
| 2.003 ms 实测 | 3.164797 V（偏差 0.000398 V） | 3.165218 V（偏差 0.000022 V，脚本输出约 22 µV） |
| 覆盖范围 | RC + 整流 | 仅 RC |

引用时需注明采样方式，否则同一检查点会出现两个不同的「实测值」。B 侧误差直接引用 `check_rc.py` 的输出（约 22 µV，即 0.000022 V）；若用两个已单独舍入的显示值相减会得到 0.000023 V，属舍入差异，不另作记录。

本次用仓库脚本对成员 B 的三份归档 RAW 复算，结果见 [d6-rc-interpolation-recheck.log](evidence/c-d6/d6-rc-interpolation-recheck.log)：`desktop-fixed.raw` 与 `arm64-hap.raw` 在 2.003 ms 处均为 `error 0.000022 V`、`PASS`；`desktop-schematic.raw` 因原理图导出保存了 3 个变量，而 `check_rc.py` 按固定网表的 2 变量读取，无法解析，未从该文件取值（不影响本节结论，B 的记录本身写的是约 22 µV）。

## 6. 对验收表的影响

本轮只把预期写成可判定的检查点，**不改任何用例状态**：

| 用例 | 变化 |
|---|---|
| C3 RC 样例仿真 | 预期改为 5 个检查点（0.5 / 2.003 / 4.003 / 6.003 / 7.0 ms，容差 0.01 V、首点 0.003 V），并注明 τ=1 ms、阶跃在 1 ms；状态仍为`待验` |
| C5 整流样例仿真 | 保留三点电压检查（30 / 40 / 50 ms，容差 0.3 V），并**单列纹波检查**（稳态完整周期 `t ∈ [40, 60] ms` 内 `max(v(out)) − min(v(out))`，基准与容差待确认）；状态仍为`待验` |
| C1、C4 | 不变（打开类用例，已通过/待验） |

C3、C5 仍依赖 HAP 内的仿真入口与包内 ngspice（成员 B 负责），本轮不改变其状态。

## 7. 本次归档

| 文件 | 用途 |
|---|---|
| `docs/MEMBER_C_D6_SAMPLE_EXPECTATIONS.md` | 本记录：预期值定义、8 个检查点、纹波检查方法、独立性分级与口径差异 |
| `docs/evidence/c-d6/d6-input-hashes.log` | 4 个输入文件的 SHA-256 复核，与 D5 归档一致 |
| `docs/evidence/c-d6/d6-rc-interpolation-recheck.log` | 用 `check_rc.py` 复算 B 的归档 RAW，2.003 ms 误差 0.000022 V |
| `docs/MEMBER_C_ACCEPTANCE.md` | C3 预期改为 5 个检查点；C5 保留三点电压并新增独立纹波检查；桌面基线表补充预期值来源说明 |
| `docs/MEMBER_C_PLAN.md` | 追加 D6 进展 |
| `tests/files/samples/README.md` | 补充整流预期值单一来源的说明 |

未新增仿真证据：本轮未重跑 `verify_samples.py`，第 3 节实测值全部引用 D5 归档 `docs/evidence/c-d5/verify-samples.log`；纹波检查只固化方法，基准与容差待用包内波形确认。
