# D17 · Caneda 商店截图

2026-12-10，成员 A。下面四张 JPEG 按建议的上架顺序排列，均为 **2560 × 1440（16:9）** 的模拟器原图，单张最大 377,233 字节。每组先展示原理图，再展示该次运行生成的波形，供组长终审。[AGC 草稿截图要求](LEADER_D13_RELEASE_GAPS.md)

| 顺序 | 商店配文 | 原图 |
| --- | --- | --- |
| 1 | 在原理图中查看 RC 低通电路的连线、元件值和瞬态仿真设置。 | [RC 低通原理图](evidence/a-d17/01-rc-schematic.jpeg) |
| 2 | 对照阶跃输入与电容充电曲线，查看 0–7 ms 内的输出变化。 | [RC 输入与输出波形](evidence/a-d17/02-rc-waveform.jpeg) |
| 3 | 查看二极管整流电路中的交流源、负载电阻和滤波电容。 | [二极管整流原理图](evidence/a-d17/03-rectifier-schematic.jpeg) |
| 4 | 对照三个周期的正弦输入与整流滤波后的输出。 | [整流输入与输出波形](evidence/a-d17/04-rectifier-waveform.jpeg) |

## 取图记录

- 使用组长为 A 指定的 x86_64 品牌预览包 `caneda-1.0.0-x86_64-preview-debug.hap`，构建基线为 `6ac2829ab22f4869e2d8b332e3f92b0ceaadeb1e`。解压后 SHA-256 为 `572396795BB5AE2181730DBC4ABF0EEA678D27EFB112F4F6B1A7BD01576B7FB9`，与[团队候选包草稿发布说明](https://github.com/xiaotaop/caneda-harmonyos/releases/tag/untagged-d0edbf24f0a781c1faa6)一致。
- 安装到独立的 PC/2in1 模拟器后，设备报告 HarmonyOS 7.0.0.107（SP8）、API 26、x86_64。包管理器回读 `com.caneda.desktop` 版本 `1.0.0 (1000000)`，本次安装的 `updateTime` 为 `1796883751415`。
- 分别用 `QAbility` 打开包内的 `rc-lowpass.xsch` 和 `diode-rectifier.xsch`。通过 View 菜单调整原理图显示范围，取图后依次执行 Simulate 和 View circuit simulation，在同一次运行的结果页取对应的波形图。
- 用 `snapshot_display` 按模拟器原生分辨率截取整屏，通过 HDC 取回原始 JPEG。已逐张检查电路及波形内容、图例和坐标轴，并逐文件核对格式、尺寸及大小。
