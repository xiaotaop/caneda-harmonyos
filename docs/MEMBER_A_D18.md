# D18 · 原理图编辑与 B6 独立复测

2026-12-11，成员 A。在 API 26、HarmonyOS 7.0.0.107、x86_64 PC/2in1 模拟器上，R1 改值后保存、重开通过；[工单 #62](https://github.com/xiaotaop/caneda-harmonyos/issues/62) 的缺库提示、保存保真、位号分配和恢复库重开均通过。本次使用三个模拟器调试 HAP，正式签名发布包由组长核验。

| 被测 HAP | 解压后 SHA-256 | 设备包管理器 updateTime |
| --- | --- | --- |
| [D17 品牌预览包](https://github.com/xiaotaop/caneda-harmonyos/releases/tag/untagged-d0edbf24f0a781c1faa6) | `572396795BB5AE2181730DBC4ABF0EEA678D27EFB112F4F6B1A7BD01576B7FB9` | `1796883751415` |
| [B6 主修复候选包](https://github.com/xiaotaop/caneda-harmonyos/releases/tag/untagged-b6-fix-329ab5e9) | `BC457C84A990ADEB90AFECD2D85BA48BE899109240A101F55F04BA9978504076` | `1796957566985` |
| 同一草稿发布中的恢复库测试包 | `FA4EDCE113E03FB64881ABADF8EAEB0BFB99D185C007D5F93491BB5F7AE4D01F` | `1796957780884` |

## 正常 RC 图纸

- **预览包。** 从包内 RC 样例另存到应用存储，打开 R1 的 Edit Parameters，将 R 从 `1k` 改为 `2k`，确认并保存。通过 HDC 取回副本，按位号 R1 读取 XML，电阻值为 `2k`。结束 Caneda 进程，再启动 QAbility 打开应用存储副本，画布仍显示 `R = 2k`。[保存的 XML](evidence/a-d18/rc-2k.xsch) · [重开画面](evidence/a-d18/rc-reopened.jpeg)
- **B6 主修复包。** 从包内重新打开原始 RC 样例，独立完成改值，通过 File → Save as to App Storage 保存，再结束进程并重开。取回的 XML 与重开画面均显示 R1 为 `2k`。[另存的 XML](evidence/a-d18/fix-rc-2k.xsch) · [重开画面](evidence/a-d18/fix-rc-reopened.jpeg)

## 缺库图纸

| 主修复包上的操作 | 实际结果 |
| --- | --- |
| 打开包内的 b6-missing-library.xsch | Missing symbols 对话框指出 Voltage Source Pulse 缺少 MissingLib，关闭后可查看 R1、C1、Sim1。[提示原图](evidence/a-d18/b6-open.jpeg) |
| 另存到应用存储，再仅删除 R1 并按 Ctrl+S | 另存副本保留 R1；删除后落盘的副本仅余 C1、Sim1 和缺库的 V1。两个阶段均取回 XML。结束进程并重开后再次出现缺库提示，关闭后可见 C1、Sim1 及原 R1 位置的断口。[另存](evidence/a-d18/b6-as.xsch) · [删除并保存](evidence/a-d18/b6-after-delete.xsch) · [重开画面](evidence/a-d18/b6-reopen.jpeg) |
| 重新打开包内负例，用 Tools → Quick insert 放置 Voltage Source，另存新副本 | 新元件为 Sources/V2。原 MissingLib/V1 保留，两者位号不同。[双电压源 XML](evidence/a-d18/b6-two-sources.xsch) |

使用仓库的[字段检查脚本](../tests/files/check_missing_library_preserve.py)将上述三份输出逐一与[原始负例](../tests/files/corrupt/missing-library.xsch)对照，三次均通过。V1 保留坐标 `80,220`、变换矩阵、库、符号名、位号、属性可见性，以及 `V1=0, V2=5, td=1m, tr=1u, tf=1u, PW=20m, per=40m`。从仓库根目录可复算：

```sh
check=tests/files/check_missing_library_preserve.py
before=tests/files/corrupt/missing-library.xsch
out=docs/evidence/a-d18
python "$check" "$before" "$out/b6-as.xsch" --saved-as --deleted=
python "$check" "$before" "$out/b6-after-delete.xsch"
python "$check" "$before" "$out/b6-two-sources.xsch" --saved-as --deleted=
```

**恢复原库。** 在同一实例更新安装恢复库测试包，保留应用存储。用 QAbility 打开本次实际另存的 `a-d8-.xsch`（归档名 `b6-two-sources.xsch`）。换包前、重开后取回的文件 SHA-256 均为 `6BF2261118CEA037467275460BCD5451F40E2917A5E66BEAE510C5268E024CF2`。打开时未弹缺库提示，V1 恢复脉冲源符号，V2 显示为直流源。[双电压源重开画面](evidence/a-d18/restored-two.jpeg)
