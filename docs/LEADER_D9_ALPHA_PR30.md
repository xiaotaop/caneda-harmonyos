# Caneda Alpha 联调记录 · 主干与 PR #30

2026-12-01，北京时间。提前执行三周分工中 D9 的统一 Alpha 构建、文件选择回调和沙箱验证，并复测 PR #30 的原理图仿真动作。

## 构建与安装

| 项目 | 记录 |
|---|---|
| 主干 | `278eab12e43996ab992b481ec6808435db8876dd`，含 #28 的包内仿真和 #29 的示例入口 |
| PR #30 | `f4885ebb0df828c29cc261d5bda1549e3fdd8890` |
| 本地合成源码 | `git merge-tree --write-tree` 无冲突，Git tree `7f7a8e85e7cd8b5945a8aa06d2092dc8e0d44347` |
| 工具链 | Windows DevEco Native SDK 26.0.0.105、Qt for HarmonyOS 5.15.16、Qwt 6.1.6、ngspice 47，构建脚本传入 `-NgspiceStage` |
| HAP | 未签名调试包，`com.caneda.desktop` 1.0.0（1000000），x86_64，41,378,044 字节 |
| SHA-256 | `6261B4814FB2B922B996D2167425A287F7CC211D5366F6097748F71B9B12D609` |
| 模拟器 | Harmony PC Test，HarmonyOS 7.0.0.107 SP8、API 26、2in1、x86_64，HDC `127.0.0.1:5555` |
| 安装 | `hdc install -r` 成功，`updateTime=1796137283543`。覆盖安装保留了已有测试文件。 |

Stage 生成器的两项测试通过，Hvigor 完成 34 个任务。HAP ZIP 完整性检查通过，内含 x86_64 的 Caneda、ngspice、C++ 运行库、ngspice 许可证和两套示例。PR #30 原提交的 `desktop-and-stage` CI 通过。

[PR #30](https://github.com/xiaotaop/caneda-harmonyos/pull/30) · [安装与源码标识](evidence/leader-d9-alpha/alpha-runtime.log) · [构建日志节选](evidence/leader-d9-alpha/alpha-build.log)

## 同一 HAP 的模拟器验证

| 用例 | 实测结果 | 证据 |
|---|---|---|
| 系统文件选择取消 | 从 RC 标签打开 `File > Open...`，取消后回到同一张图。此前打开的两个波形标签保留。 | [选择器](evidence/leader-d9-alpha/12-native-open-ready.png) · [取消后](evidence/leader-d9-alpha/13-native-cancel.png) |
| 系统文件选择确认 | 在同一入口从「下载」选择 `12011650.xsch`，Caneda 收到回调并打开 RC 电路。 | [打开结果](evidence/leader-d9-alpha/15-native-confirmed.png) |
| 私有目录保存与重开 | 从系统选择器打开的 RC 用 `Save as to App Storage...` 新存为 `12013001.xsch`（3575 字节）。结束进程后重新启动，PID 20869 → 25081，从 `Open from App Storage...` 重开并渲染。保存后、重开后与取回宿主的 SHA-256 均为 `8D8BBAB82EF56F245B4E71B4433A18DCF8EF4211188E2D4A4817580E4C3F2535`。 | [保存](evidence/leader-d9-alpha/17-private-saved.png) · [重开](evidence/leader-d9-alpha/19-private-reopened.png) · [取回副本](evidence/leader-d9-alpha/12013001.xsch) |
| 两套示例与波形 | 从 `Help > Example circuits...` 分别打开原始 RC 和二极管整流电路并仿真。RC 的 `run-dZOJHe` 显示 0–7 ms 波形，整流的 `run-XArRHA` 显示 0–60 ms 波形，均包含 `v(in)` 和 `v(out)`。 | [示例列表](evidence/leader-d9-alpha/03-example-list.png) · [RC 波形](evidence/leader-d9-alpha/07-rc-waveform.png) · [整流波形](evidence/leader-d9-alpha/10-diode-waveform.png) |
| 仿真动作与结果归属 | 尚未运行的 RC 仅启用仿真，成功后波形、日志和网表可用。切换到尚未运行的整流图纸时，三个产物入口禁用。运行整流后打开该图纸的波形。 | [RC 运行前](evidence/leader-d9-alpha/05-rc-menu-before.png) · [RC 成功后](evidence/leader-d9-alpha/06-rc-menu-after.png) · [切到整流运行前](evidence/leader-d9-alpha/08-diode-before-own-run.png) |
| 失败与重试 | 在已由私有目录重开的 RC 图纸上先用 1 kΩ 仿真成功，再将 R1 改为 `invalid`。失败后波形禁用，仿真、日志和网表仍可用，日志提示无效参数。将同一图纸的 R1 改为 2 kΩ 重试，`input.net` 中为 `RR1 in out 2000`，`run-prZoYB` 日志显示 719 个点，打开了上升较慢的新波形。两次属性修改用于内存测试，磁盘副本的哈希保持一致。 | [失败菜单](evidence/leader-d9-alpha/26-simulation-failed-actions.png) · [失败诊断](evidence/leader-d9-alpha/27-failed-run-log.png) · [重试网表](evidence/leader-d9-alpha/30-retry-netlist.png) · [重试波形](evidence/leader-d9-alpha/31-retry-waveform.png) · [719 点日志](evidence/leader-d9-alpha/32-retry-log.png) |

[安装、进程、SHA-256 和运行目录记录](evidence/leader-d9-alpha/alpha-runtime.log)

## 实测发现与待补项

- 同一图纸先成功再失败时，红色失败提示会与上一次蓝色成功提示同时显示。波形动作已按失败状态正确禁用，建议让提示只保留最近一次运行状态。[截图](evidence/leader-d9-alpha/26-simulation-failed-actions.png)
- 两套波形已在应用内打开，HDC shell 读取私有运行子目录返回 `Permission denied`。RAW 导出和逐点数值误差仍待核对。
- 模拟器已覆盖运行前、完成后、失败和重试。短样例的后台运行窗口未单独截获，运行中切换标签的专项证据沿用 #30 的桌面探针记录。
