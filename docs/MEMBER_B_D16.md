# D16 · 截断波形修复与桌面回归

2026-12-09，成员 B。使用 Ubuntu 22.04 x86_64、Qt 5.15.3、Qwt 6.1.4。对照版本的仿真与波形源码与 [D14 冻结提交](LEADER_D14_FEATURE_FREEZE.md) 一致。

## 复现与修复

[D9 截断样例](evidence/c-d9/d9b-result-truncated.raw.gz)声明有 719 个采样点，文件实际只有 718 个。旧版打开文件后绘出 719 个点，最后一个点是虚构的 0 s、0 V，曲线在末尾折回原点。

Caneda 现在校验 ASCII RAW 的采样索引和数值，读完整个 plot 后才交给图表。遇到提前结束、错误索引或无效数字时，关闭提示后可以继续打开其他文档。从命令行启动且所有输入均打开失败时，恢复到空白原理图。

## 回归结果

| 输入 | 结果 |
| --- | --- |
| D9 截断样例、错误点号、无效数值 | 均显示 `The waveform file is incomplete or invalid.`。关闭提示后仍有可用主窗口，未出现波形。 |
| [完整 RC](evidence/c-d9/d9b-result.raw.gz) | 图表的 719 个时间及输出电压坐标与 RAW 逐点一致。 |
| [完整整流](evidence/c-d10/d10-diode.raw.gz) | 图表的 6,008 个时间及输出电压坐标与 RAW 逐点一致。 |
| 同一 RC 网表的 ASCII 与二进制 RAW | ngspice 47 生成两份 RAW，各显示 719 点。最大时间差 8.67 × 10⁻¹⁹ s，最大电压差 8.88 × 10⁻¹⁶ V。 |
| RC 复数 AC ASCII RAW | 31 个幅频点，范围 10 Hz–10 kHz，幅值与一阶 RC 解析解的最大偏差为 7.11 × 10⁻¹⁵ dB。 |

## 复跑截断样例

在仓库根目录运行。将 `caneda` 设为已安装的 Caneda 可执行文件绝对路径。

```sh
probe_source="$PWD/tests/simulation/raw-chart"
work=$(mktemp -d)
gzip -dc docs/evidence/c-d9/d9b-result-truncated.raw.gz > "$work/truncated.raw"
mkdir "$work/probe"
(cd "$work/probe" && qmake "$probe_source/probe.pro" && make)
QT_QPA_PLATFORM=offscreen QT_PLUGIN_PATH="$work/probe/plugins" \
  CANEDA_RAW_EXPECT_REJECTION=1 "$caneda" -plugin caneda_raw_chart "$work/truncated.raw"
```

探针在错误提示出现且关闭后主窗口可用、没有可见波形时返回 0。

## 候选包复验

本轮没有拿到组长统一候选 HAP，本机 HDC 未连接目标。成员 C 的 [D16 自测包](https://github.com/xiaotaop/caneda-harmonyos/pull/57)验证了保存失败提示，仿真仍需在团队候选包上复跑 [D12 同包验收步骤](MEMBER_B_D12.md)及本页截断样例。D15 的[输出读取异常](MEMBER_C_D15_CLEAN_INSTALL.md)仍需随候选包复现并定位。
