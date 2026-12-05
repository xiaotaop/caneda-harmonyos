# 成员 B · D12 仿真日志与候选包复验

2026-12-05。补归档 D11 的完整桌面引擎日志，并将鸿蒙端 RC、整流、桌面中断恢复的输入、输出和验证范围关联起来。

| 用例与环境 | 归档产物 | 已核对结果 |
|---|---|---|
| RC 低通，x86_64 鸿蒙 D9-b 调试 HAP，API 26、ngspice 47 | [网表](evidence/c-d9/d9b-input.net) · [日志](evidence/c-d9/d9b-simulation.log) · [RAW](evidence/c-d9/d9b-result.raw.gz) · [包哈希和回传](MEMBER_C_D9_RC_FLOW.md) | 719 点，0–7 ms，5/5 检查点通过。 |
| 二极管整流，x86_64 鸿蒙 D10 调试 HAP，API 26、ngspice 47 | [网表](evidence/c-d10/d10-input.net) · [日志](evidence/c-d10/d10-simulation.log) · [RAW](evidence/c-d10/d10-diode.raw.gz) · [包哈希和回传](MEMBER_C_D10_RECTIFIER_CORRUPT.md) | 6008 点，0–60 ms，3/3 检查点通过。40–60 ms 的峰峰纹波为 0.361087 V，纹波验收容差待确认。 |
| 瞬态中断、修正与重复运行，桌面 Qt 5.15.3、libngspice 36 | [旧版中断](evidence/b-d12/desktop-abort-before.log) · [首轮成功](evidence/b-d12/desktop-first.log) · [修复后中断](evidence/b-d12/desktop-abort-after.log) · [修正后重试](evidence/b-d12/desktop-retry.log) · [再次运行](evidence/b-d12/desktop-repeat.log) · [运行目录与网表哈希](evidence/b-d12/recovery-runs.txt) | 同一失败网表在旧版留下 138 点的部分波形。修复后保留失败日志和输入网表，波形入口禁用。三次有效运行各 708 点、覆盖 0–7 ms，数据逐点一致。 |

用两份鸿蒙原始网表复跑了桌面 ngspice 47。RC 和整流的采样网格分别完全一致，两端逐点最大电压差分别为 1.87 × 10⁻¹⁴ V 和 1.88 × 10⁻¹³ V。[数值对照和复跑命令](MEMBER_B_D10.md)

两份鸿蒙成功日志均出现 `can't find the initialization file spinit`，随后完成了预定瞬态区间，且 RAW 检查通过。中断用例的判据是 `Timestep too small` 与 `run simulation(s) aborted`，并核对界面动作和输出文件。旧版日志中的 `ASCII raw file` 也可能出现在中断后，须结合时间范围和引擎诊断判断。

## 同一候选 HAP 的复验和取证

1. 记录 HAP 文件名、SHA-256、源码提交、ngspice 版本、模拟器镜像、API 和 ABI。选用包含 [#40](https://github.com/xiaotaop/caneda-harmonyos/pull/40) 的调试候选 HAP，在同一包上完成两套样例及中断恢复。
2. 打开包内 RC 和整流样例，各执行 **Tools → Simulate**。从发起原理图打开 **Show circuit netlist**、**Show simulation log** 和 **View circuit simulation**，确认波形包含 `v(in)` 和 `v(out)`。开始下一轮前分别用 **File → Save as to App Storage…** 把三个文件另存到应用私有目录根。给归档目录和文件名加上用例及轮次，记录对应的 `simulations/run-…` 目录，避免不同轮次混用产物。
3. 对[行为电压源样例](../tests/simulation/recovery/behavioural-source.xsch)先跑有效表达式 `sin(1000*time)`，再通过属性对话框改为 `(time < 1m ? 0 : (v(out) > 0.5 ? 0 : 1))` 触发中断。检查波形入口禁用，从 **Open from App Storage…** 在本轮运行目录内检查输出；归档本轮网表和日志。将表达式改回有效值，重跑两次，确认各轮使用独立目录并到达 7 ms。[D11 桌面复跑](MEMBER_B_D11.md#复跑)
4. 取回另存副本并计算 SHA-256。以下为 RC 一轮在团队测试实例中的目录与命名示例。

```sh
target=127.0.0.1:5555
files=/data/app/el2/100/base/com.caneda.desktop/files
mkdir -p evidence/rc-01
for name in input.net simulation.log result.raw; do
  hdc -t "$target" file recv "$files/rc-01-$name" "evidence/rc-01/$name"
done
(cd evidence/rc-01 && shasum -a 256 input.net simulation.log result.raw > SHA256SUMS)
python3 tests/files/check_raw_checkpoints.py evidence/rc-01/result.raw tests/files/samples/expected.json rc-lowpass
```

整流用相同检查器和 `diode-rectifier` 判据。中断轮归档网表和日志，并记录波形动作及本次运行目录的检查结果。

当前已有两套鸿蒙调试 HAP 的样例证据和桌面中断回归。含 #40 的候选 HAP 同包复验及整流纹波判据留待团队确认。
