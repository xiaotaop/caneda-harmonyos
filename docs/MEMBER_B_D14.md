# 成员 B · D14 同一 Alpha 包的数值对照

2026-12-07。从成员 C 的 D14 同包回归取回 RC 和整流的归档 RAW，独立复算全部采样和检查点。实测包为 x86_64 API 26 调试 HAP，源码 `0a0df52c`，HAP SHA-256 `C3F7C734C8223C5F5A5DB698BDD5FAE97E1485381C5F9693C2FF16823BDD0E6E`。[成员 C 的取证与 RAW](https://github.com/xiaotaop/caneda-harmonyos/blob/7698a154ce88e1f1558813f6cc18dfd03ca41b45/docs/MEMBER_C_D14_ALPHA_TWO_FLOWS.md)

| 样例 | D14 点数与区间 | 样例检查点 | 对桌面 ngspice 47 的 `v(out)` 最大差 |
|---|---|---|---:|
| RC 低通 | 719，0–7 ms | 5/5 通过，最大偏差 0.000398 V | 1.87 × 10⁻¹⁴ V |
| 二极管整流 | 6008，0–60 ms | 3/3 通过，最大偏差 0.093940 V | 1.88 × 10⁻¹³ V |

按列名比较，D14 的 `time`、`v(in)` 和 `v(out)` 与 D9-b RC、D10 整流的鸿蒙归档逐点完全一致。桌面对照使用此前从鸿蒙取回的原始输入网表，以 ngspice 47 重新运行。两端时间网格相同，电压差均小于 1 nV 的数值对照门槛。[对照输出与未压缩 RAW 哈希](evidence/b-d14/alpha-numeric-comparison.txt)

整流在 40–60 ms 的 2001 个点内，最低 8.888411335 V，最高 9.249498781 V，峰峰纹波 **0.361087446 V**。该值与 D10 及桌面复跑一致，可作为冻结包复验的参考值。C5 纹波验收容差仍待组长确认。[样例检查点](../tests/files/samples/expected.json) · [D10 对照](MEMBER_B_D10.md)

## 冻结候选包

已核对 `release/harmony-first` 指向 `c1f8217c`。与 D14 Alpha 的 `0a0df52c` 相比，两提交的差异均为 D13 归档文档和证据。D15 仍需按新 HAP 的实际 SHA-256 记录两套样例，并在同一包上复测 #40 的中途中断、修正与重复运行。[组长冻结记录](https://github.com/xiaotaop/caneda-harmonyos/pull/51) · [同包取证步骤](MEMBER_B_D12.md#同一候选-hap-的复验和取证)

## 复跑

在仓库根目录执行。桌面 `ngspice` 使用 47，D14 归档固定到实测证据的提交。

```sh
work=$(mktemp -d)
alpha=7698a154ce88e1f1558813f6cc18dfd03ca41b45
git fetch origin "$alpha"
git show "$alpha:docs/evidence/c-d14/d14-rc.raw.gz" > "$work/rc-ohos.raw.gz"
git show "$alpha:docs/evidence/c-d14/d14-diode.raw.gz" > "$work/diode-ohos.raw.gz"
git show HEAD:docs/evidence/c-d9/d9b-input.net > "$work/rc.net"
git show HEAD:docs/evidence/c-d10/d10-input.net > "$work/diode.net"
for sample in rc diode; do
  LC_ALL=C SPICE_ASCIIRAWFILE=1 ngspice -n -b -r "$work/$sample-desktop.raw" "$work/$sample.net"
done
python3 tests/files/check_raw_checkpoints.py "$work/rc-ohos.raw.gz" tests/files/samples/expected.json rc-lowpass
python3 tests/files/check_raw_checkpoints.py "$work/diode-ohos.raw.gz" tests/files/samples/expected.json diode-rectifier
python3 tests/files/compare_raw_waveforms.py "$work/rc-ohos.raw.gz" "$work/rc-desktop.raw"
python3 tests/files/compare_raw_waveforms.py "$work/diode-ohos.raw.gz" "$work/diode-desktop.raw" --ripple-window 0.04 0.06
```
