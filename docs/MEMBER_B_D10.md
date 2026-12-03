# 成员 B · D10 RC 和整流波形对照

2026-12-03。用成员 C 在 API 26、x86_64 鸿蒙 PC 模拟器取回的 RAW，与桌面 macOS arm64 的 ngspice 47 重跑结果对照。桌面使用从对应 HAP 取回的原始 `input.net`。RC 来自 D9-b，整流来自在 D9-b 上补入负例资源的 D10 调试包。两份 HAP 使用同一源码基线 `29f3a426` 和同一内嵌 ngspice 47。[RC 采集记录](MEMBER_C_D9_RC_FLOW.md) · [整流采集记录](https://github.com/xiaotaop/caneda-harmonyos/blob/31964eb4d1a6c07d23ca7624707a35a516f3fb8c/docs/MEMBER_C_D10_RECTIFIER_CORRUPT.md)

## 数值结果

按列名对齐 `time`、`v(in)` 和 `v(out)`，因为 RAW 的电压列顺序随写出方式而异。两端的时间网格完全一致，无需插值即可逐点比较。对照工具使用 1 nV 的绝对电压差作为本次同网表回归门槛，样例本身的检查点仍使用 [expected.json](../tests/files/samples/expected.json) 的容差。

| 用例 | 点数与时间范围 | 两端 `v(in)` 最大差 | 两端 `v(out)` 最大差 | 样例检查点与最大偏差 |
|---|---|---:|---:|---|
| RC 低通 | 719，0–7 ms | 0 V | 1.87 × 10⁻¹⁴ V | 5/5，0.000398 V |
| 二极管整流 | 6008，0–60 ms | 2.66 × 10⁻¹⁵ V | 1.88 × 10⁻¹³ V | 3/3，0.093940 V |

整流 `v(out)` 在 40–60 ms 的 2001 个采样点中，最低 8.888411335 V，最高 9.249498781 V，峰峰纹波 **0.361087446 V**。两端在所列精度下一致，与仓库描述中的约 0.36 V 相符。纹波验收容差仍待确认。[逐点对照、检查点和原始输入哈希](evidence/b-d10/trace-correlation.txt)

## 复跑

从仓库根目录运行以下命令，`ngspice` 使用桌面版本 47。整流输入锁定到成员 C 实测的提交。

```sh
work=$(mktemp -d)
diode_commit=31964eb4d1a6c07d23ca7624707a35a516f3fb8c
git fetch origin "$diode_commit"
git show HEAD:docs/evidence/c-d9/d9b-input.net > "$work/rc.net"
git show HEAD:docs/evidence/c-d9/d9b-result.raw.gz > "$work/rc-ohos.raw.gz"
git show "$diode_commit:docs/evidence/c-d10/d10-input.net" > "$work/diode.net"
git show "$diode_commit:docs/evidence/c-d10/d10-diode.raw.gz" > "$work/diode-ohos.raw.gz"
for sample in rc diode; do
  LC_ALL=C SPICE_ASCIIRAWFILE=1 ngspice -n -b -r "$work/$sample-desktop.raw" "$work/$sample.net"
done
python3 tests/files/compare_raw_waveforms.py "$work/rc-ohos.raw.gz" "$work/rc-desktop.raw"
python3 tests/files/compare_raw_waveforms.py "$work/diode-ohos.raw.gz" "$work/diode-desktop.raw" --ripple-window 0.04 0.06
```
