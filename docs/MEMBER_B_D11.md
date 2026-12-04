# 成员 B · D11 仿真中断、编辑与重跑

2026-12-04。部分瞬态分析中断后，libngspice 的 `run` 仍可返回零并保留一段采样。旧版 Caneda 将这个 plot 作为成功结果。本次使用行为电压源复现：初始电路可求解，约 1 ms 时无法收敛，日志报告 `Timestep too small` 和 `run simulation(s) aborted`。

Caneda 现在根据引擎的中断诊断判定本轮失败，并保留 `input.net` 与 `simulation.log`。本轮波形入口停用，不生成 `result.raw`。下一次运行仍使用同一引擎，开始前清除旧电路、plot 和中断标记。

## 回归结果

在 Ubuntu 22.04、Qt 5.15.3、libngspice 36 上，通过实际 Caneda 的原理图属性对话框编辑行为源表达式。四次运行始终使用同一张原理图。

| 用例 | 结果 |
|---|---|
| 首轮有效表达式 | 708 点，运行到 7 ms。 |
| 改为在约 1 ms 失去解的表达式 | 旧版生成 138 点的部分 RAW，并启用波形。修复后保留诊断和网表，波形入口停用。 |
| 将表达式改回有效值并重试 | 708 点，运行到 7 ms。 |
| 不修改图纸，再运行一次 | 708 点，运行到 7 ms。三份成功结果逐点一致。 |

桌面 ngspice 47 的命令行也复现了相同的中断诊断和 138 个部分点。新改动的鸿蒙 HAP 复验待完成。[本机实测](evidence/b-d11/recovery.txt)

## 复跑

使用 [D8 的桌面构建](MEMBER_B_D8.md#桌面复跑)，将 `caneda` 设为启用包内引擎的 Caneda 安装路径。从仓库根目录运行：

```sh
checkout="$PWD"
work=$(mktemp -d)
(cd "$work" && qmake "$checkout/tests/simulation/recovery/probe.pro" && make)
cp tests/simulation/recovery/behavioural-source.xsch "$work/"
export QT_QPA_PLATFORM=offscreen QT_PLUGIN_PATH="$work/plugins"
export XDG_CONFIG_HOME="$work/config" XDG_DATA_HOME="$work/data"
export CANEDA_D11_RUNS="$XDG_DATA_HOME/Caneda/Caneda/simulations"
"$caneda" -plugin caneda_simulation_recovery "$work/behavioural-source.xsch"
```

探针通过时退出码为 0，并打印三个 `success` 目录和一个 `aborted` 目录。每次运行的诊断与结果留在 `CANEDA_D11_RUNS` 下。
