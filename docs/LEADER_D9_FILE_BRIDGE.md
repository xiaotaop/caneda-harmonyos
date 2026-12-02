# Caneda D9 · 统一 Alpha 构建与文件桥接回归

2026-12-02，北京时间。完成 三周分工中组长的 D9 构建、文件选择回调和沙箱路径验证。

## 验证对象

| 项目 | 记录 |
|---|---|
| 源码 | 主干 `278eab12e43996ab992b481ec6808435db8876dd` 和 PR #30 `f4885ebb0df828c29cc261d5bda1549e3fdd8890` 的本地合成树 `7f7a8e85e7cd8b5945a8aa06d2092dc8e0d44347` |
| 工具链 | DevEco Native SDK 26.0.0.105、Qt for HarmonyOS 5.15.16、Qwt 6.1.6、ngspice 47 |
| HAP | `com.caneda.desktop` 1.0.0（1000000），x86_64 未签名调试包，41,377,948 字节 |
| HAP SHA-256 | `BCF77B0843BFBE2B23C95824A0E3802E1CE97939555380E324F5F1C0B57AA1C5` |
| 模拟器 | Harmony PC Test，HarmonyOS 7.0.0.107 SP8、API 26、2in1、x86_64，HDC `127.0.0.1:5555` |
| 安装 | 覆盖安装成功，`updateTime=1796189277819`。安装后的 Caneda 进程 PID 为 4581。 |

Stage 生成器两项测试通过，Hvigor 完成 34 个任务。HAP 已核对 ZIP 完整性、包名版本、x86_64 ELF、ngspice 许可证和两套样例。

[源码标识](evidence/leader-d9-file-bridge/source-revisions.txt) · [构建日志节选](evidence/leader-d9-file-bridge/d9-build.log)

## 同包回归

| 用例 | 实测结果 |
|---|---|
| 系统选择器取消 | 从包内 RC 打开 `File > Open...`，点击取消后返回原原理图。[选择器](evidence/leader-d9-file-bridge/03-system-open-ready.png) · [取消后](evidence/leader-d9-file-bridge/04-system-open-cancelled.png) |
| 系统另存和打开回调 | 通过 `File > Save as...` 在「下载」生成 `2026120201.xsch`。关闭标签后，从 `File > Open...` 选中新文件并确认。Caneda 打开同名标签，RC 电路正常渲染。[另存](evidence/leader-d9-file-bridge/07-system-saved.png) · [选文件](evidence/leader-d9-file-bridge/09-open-new-copy-picker.png) · [重开](evidence/leader-d9-file-bridge/10-system-reopened.png) |
| 私有目录持久化 | 将 R1 从 1 kΩ 改为 2 kΩ，使用 `Save as to App Storage...` 存为 `2026120202.xsch`（3577 字节）。经 `File > Quit` 确认旧进程结束，再启动 Caneda（PID 4581 → 8756），从 `Open from App Storage...` 重开副本。宿主读回 XML 确认 `R=2000`。保存后、重开后及宿主文件 SHA-256 均为 `A15D367DAC51E15A18C8E4CB2B2B27BD66E8A4B64EBF9790835965D5E48362AE`。[保存](evidence/leader-d9-file-bridge/14-private-saved.png) · [重开](evidence/leader-d9-file-bridge/18-private-2kohm.png) · [取回的工程](evidence/leader-d9-file-bridge/2026120202.xsch) |
| 重开后仿真 | 对重开的 2 kΩ RC 发起仿真。新目录 `run-cOyunD` 写出 `result.raw`，应用显示 `v(in)` 和 `v(out)`，日志记录 719 个采样点。[波形](evidence/leader-d9-file-bridge/20-private-rc-waveform.png) · [应用内日志](evidence/leader-d9-file-bridge/21-private-rc-log.png) |

[安装、进程和哈希记录](evidence/leader-d9-file-bridge/d9-runtime.log)

本次仿真日志报告找不到初始化文件 `spinit`，该 RC 用例仍完成仿真并显示波形。此次确认了输出点数与波形显示，RAW 的逐点数值对照待补。

## PR 记录

[PR #30](https://github.com/xiaotaop/caneda-harmonyos/pull/30) 和 [PR #31](https://github.com/xiaotaop/caneda-harmonyos/pull/31) 在 2026-12-02 核对时 CI 均已通过，尚待指定组员审核。#31 归档 12 月 1 日的先行联调，本文关联 12 月 2 日重建和实测的 HAP。
