# D7 组长核对 · 交互、仿真与工程文件

2026-11-30，北京时间。依据三周计划核对三条链路，并记录 D8 的接续条件。源码基线为 `main@7cf6e73687421e37fceba5fca0fbf3cf7a389fb4`，该提交的桌面构建和 Stage 生成器检查通过。[主干 CI](https://github.com/xiaotaop/caneda-harmonyos/actions/runs/46232175972)

## 本轮使用的 HAP

| 项目 | 值 |
|---|---|
| 构建 | Windows，DevEco Native SDK 26.0.0.105，Qt for HarmonyOS 5.15.16，Qwt 6.1.6 |
| 调试包 | `com.caneda.desktop` 1.0.0（1000000），x86_64，33,952,372 字节 |
| SHA-256 | `2358bc81ce64acad4ef10de1b7a4ae55c3c269c85483632561dd7e02c12aef46` |
| 运行环境 | DevEco Studio MateBook Pro 模拟器，HarmonyOS 7.0.0.107 SP8，API 26，2in1，x86_64 |

按 [构建说明](../platform/harmonyos/README.md#build-and-locate-the-hap) 在新目录交叉编译和打包。模拟器覆盖安装成功。本轮用此调试包独立验证，组员 PR 中的结果仍各自对应其原始包。

## 三条链路

| 链路 | D7 核对结果 | 后续负责人 |
|---|---|---|
| A · 原理图属性与缩放 | **通过本轮复测。** 打开包内 RC，双击 R1，再双击属性表中 `R` 的 `Value` 单元格，把 `1k` 改为 `2000`，点 OK。用 `View > Zoom in` 和 `Zoom out` 验证画布先放大再缩小。重开后的副本仍显示修改值。 | A 用该操作复用属性测试，和 B 对接仿真入口、失败提示及结果归属。A 的 [#23](https://github.com/xiaotaop/caneda-harmonyos/pull/23) 是 D6 入口核对，等 B 审核。 |
| B · x86_64 HAP 内固定 RC | **阻断。** 此包清单中无 `libngspice.so`，模拟器点击 Simulate 后显示 `Missing simulator backend...`。在桌面复算 B 归档的 arm64 探针 RAW，719 个点，5 个检查点均在 3 mV 容差内。x86_64 包内运行与新 RAW 回传仍待验证。 | B 提供可安装的 x86_64 探针 HAP、对应源码和 SHA-256，按探针说明取得本次 RAW。组长用相同 ABI 模拟器复核。 |
| C · 保存、退出、重启、重开 | **通过本轮新副本复测。** 用 `Save as to App Storage...` 把已编辑的 RC 另存为 `113007.xsch`，再用 `File > Quit` 退出。确认进程消失后重启，从 `Open from App Storage...` 打开该副本。退出前与重开后 SHA-256 一致，取回 XML 确认为 `R=2000`。 | C 的 [#24](https://github.com/xiaotaop/caneda-harmonyos/pull/24) 仍按原包补可解码截图和保存回归。这次验证用的是另存新副本，同一路径覆盖保存 A3 留待补验。 |

记录见 [模拟器复测日志](evidence/leader-d7/recheck.log)、[重开截图](evidence/leader-d7/reopened-copy.jpeg)、[缺后端提示](evidence/leader-d7/missing-simulator.jpeg)及[取回的测试副本](evidence/leader-d7/113007.xsch)。测试副本仅用于属性和持久化验证，固定 RC 数值对照使用原始网表或未编辑的样例。

## D8 接续

1. **优先解除 x86_64 仿真阻断。** B 交付现有 x86_64 探针包，或重建并记录新 SHA-256。安装到 API 26 x86_64 PC 模拟器，运行固定 RC，使用 HDC 取回本次 `shared.raw`，执行 `python tests/simulation/check_rc.py --raw <shared.raw>`，并保留运行日志。[探针安装、取回及校验命令](../tests/simulation/ohos-hap/README.md)
2. **确认文件和资源入口。** 组长与 C 继续核对系统选择器选中和取消、应用私有目录及两套样例资源。C 按 [#24 审核记录](https://github.com/xiaotaop/caneda-harmonyos/pull/24#pullrequestreview-6107393981) 修订后由组长复审。A 与 C 可并行处理各自 PR。
3. **接通统一 Alpha。** 固定 RC 在 x86_64 应用进程内跑通后，B 接入 Caneda C++ 网表导出与包内引擎，A 对接发起原理图和本次结果的归属。组长从集成后的主干打包，C 再用同一 HAP 验证完整 RC 流程。[仿真接口约定](MEMBER_B_D6.md)
