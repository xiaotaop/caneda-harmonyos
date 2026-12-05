# 成员 C · 工程文件与质量执行计划

目标是在同一个首发 HAP 中保证工程读写可靠、两套样例可跑通，并产出商店材料初稿。团队只用 DevEco Studio 模拟器验收。主分支由组长合并，C 审核 B 的 PR，C 的 PR 由组长审核。

工作量：工程读写与异常保护 12；元件库与样例资源 9；端到端与文件回归 13；商店文案、权限和开源清单初稿 6。

| 日期 | 成员 C 的工作和验收证据 |
|---|---|
| 11/24（D1） | 建立验收表；产出并验证 RC 低通与二极管整流两套样例；核对沙箱路径与文件读写可行性。 |
| 11/25–11/26（D2–D3） | 验证沙箱路径与文件读写；验证工程保存后重开。 |
| 11/27–11/28（D4–D5） | 验证读写接口及取消、损坏文件用例；更新样例和验收表。 |
| 11/29–12/01（D6–D8） | 确认两套样例预期结果；回归保存、退出、重启、打开；接通示例工程和资源路径。 |
| 12/02–12/04（D9–D11） | 验证完整 RC 流程；跑整流样例与损坏文件用例；验证保存失败与取消提示。 |
| 12/05–12/07（D12–D14） | 起草商店文案与开源清单；汇总模拟器通过项与待补验项；用同一 Alpha 包跑两套端到端流程。 |
| 12/08–12/14（D15–D21） | 干净安装回归；修复文件阻断问题并提交材料初稿；复跑两套样例；归档包号与测试记录。 |

## D1 交付

今天是 D1（2026-11-24，周二）。按总计划，成员 C 在 D1 要"建立验收表，准备两套样例"。两项均已落地：

1. **两套样例**（`tests/files/samples/`）
   - `rc-lowpass/`：脉冲源 + 1 kΩ + 1 µF，时间常数 1 ms，有闭式解可对照。
   - `diode-rectifier/`：50 Hz 正弦源 + 二极管 + 1 kΩ ∥ 470 µF，覆盖二极管模型与稳态纹波。
   - 两者都是普通 `.xsch`，坐标落在网格上，可在模拟器里直接编辑。
2. **验收表**（`docs/MEMBER_C_ACCEPTANCE.md`）：列出 D1 起需要逐条留证的项目、构建号、环境、步骤与预期结果。

## D2 进展（2026-11-25）

D2 计划的两项——验证沙箱路径与文件读写、验证工程保存后重开——都以同一个 HAP 为前提。目前仍没有 Qt for HarmonyOS SDK 和 Caneda 的 HAP，应用级验收无法执行。

本次完成的是保存与重开链路的源码核对，连同 5 项待复核发现（R1–R5）和 HAP 就绪后的逐步执行判据，都记在 `docs/MEMBER_C_D2_WRITE_REOPEN.md`。验收表里 A2、A3、A4、A6、A7 的证据列已指向该记录，状态保持`待验`。

## D3 进展（2026-11-26）

D3 计划项「验证工程保存后重开」在该链路范围内**通过**。本日取得可安装的 Caneda HAP（`com.caneda.desktop`，x86_64），在 MateBook Pro 模拟器内完成安装、启动、打开既有 RC 样例、另存 A5 副本、关闭文档与重开该副本，重开后元件与属性值与保存前一致。A1、A3、A4 本次未执行，D5 未完成，均保持待验。

技术路径：以 Qt for HarmonyOS 5.15.16 交叉构建 Qt Core/Gui/Widgets/Svg/PrintSupport 与 `libqohos.so`，交叉构建 Qwt 6.1.6，把 Caneda 编成 `libcaneda.so` 后装入 Qt Stage 模板 HAP。元件库与样例随包下发到 `resfile`，`LIBRARYDIR` 指向该路径，因此 D2 记录中的 R5（库目录退化）在包内 `resfile` 场景下未复现（D5-O1），但不构成 D5 通过。

未覆盖项与原因（输入法授权页阻断文本注入、应用沙箱对 shell 只读）记在 `docs/MEMBER_C_D3_SAVE_REOPEN.md` §4。D4 计划项需要先解决这两点才能自动化，建议由组长在模拟器上预置输入法授权或提供可写共享目录。

## 样例验证方式

`tests/files/verify_samples.py` 在没有 GUI 的情况下复现应用的导出路径：

`FormatXmlSchematic::load` → 按几何重建网表 → `FormatSpice::generateNetlist` → ngspice

实现要点与源码保持一致：属性采用"库默认值 + 工程覆盖"的合并顺序（对应 `Component::setComponentData`），`%label`/`%port`/`%property`/`%model`/`%directive` 的展开遵循 `docs/modelsformat.h` 的规范，模型与指令按出现顺序去重后追加到文件末尾。

```sh
python3 tests/files/verify_samples.py --ngspice ngspice
```

RC 样例的检查点是有限上升沿的闭式解，整流样例是 ngspice-47 实测值。这条路径只验证"样例仍能生成正确网表并仿真"，不能替代 HAP 内的 UI 验收。

## 待确认

- 沙箱可写目录的绝对路径（依赖组长在 D2 确认的平台桥接）。
- 模拟器镜像的 API/ABI，以及文件选择回调的取消状态返回形式。
- ngspice 在包内的调用方式（成员 B 负责），决定样例是否需要附加模型文件。

## D4 进展（2026-11-27）

D4 计划项「验证工程读写接口及取消、损坏文件用例」已在模拟器内执行。被测 HAP 为 `com.caneda.desktop` 1.0.0，32,039,938 字节，SHA-256 `1eb50c2796ac9685d44f31c72bc575d6102da0df4b088c35598078b0827f0b19`；完整步骤、提示文本、源码依据和截图见 `docs/MEMBER_C_D4_WRITE_CANCEL_CORRUPT.md`。

### 已完成

- A4 通过：结束应用进程后重启（PID 7621→12031），从系统文件选择器重开已保存文档，RC 元件、连线、属性值与仿真指令完整。
- A6 通过：对包内只读路径执行保存，显示 `Cannot save document!`，应用不崩溃。
- D4 通过：取消系统打开对话框后返回原文档，应用不崩溃。
- B1–B3、B5 通过：空文件、截断 XML、非法根元素和未知元件均得到安全处理；B5 的 `NoSuchPart` 跳过记录在持久化日志中。
- 7 个负例源文件已归档到 `tests/files/corrupt/`，本轮证据归档到 `docs/evidence/c-d4/`。

### 结论边界与缺陷

- A7 部分通过：取消系统保存对话框后标题、标签页与画布内容不变；但「无残留文件」判据未核验（系统媒体目录对 shell 不可读），保留待验。
- A8 部分通过：仅覆盖**打开失败**分支（`QFile::open` 失败），首次提示可读，但关闭后出现标题为文件路径、正文为空的重复错误框。根因是 `FormatXmlSchematic::save()` 失败时未回填 `errorMessage`，外层 `MainWindow::save()` 仍再次弹框；登记为 C-D4-01。打开成功后的写入/关闭失败分支仍未验。
- B4 在 D4 时待验：`b4-future-version.jpeg` 与 B3 截图为同一文件（Git blob `3a128d43`），通用错误文案与日志都无法把拒绝结果关联到 `future-version.xsch`，缺独立证据；重复截图已从证据目录移除。D5 已补测通过，见下方 D5 进展。
- B6 部分通过：缺失库元件被跳过且工程仍可打开，但界面无提示，只有 `qWarning()` 日志；未达到“有明确提示”，登记为 C-D4-02。
- B7 部分通过：工程打开且悬空线段可见，但仿真在网表生成前被 `Missing simulator backend...` 拦截。网表跳过未连接节点仅完成源码推导（拓扑只遍历元件端口），不得记为实测通过。
- D4 结束时仍未覆盖：A1、A3、用户自定义文件名、A7 残留文件、A8 写入/关闭失败、B4、实际网表生成、C2–C6、D1 干净安装与 D5 应用自身可写目录读写。

## D5 进展（2026-11-28）

D5 计划项「更新样例和验收表」已形成当日可提交交付。完整记录见 `docs/MEMBER_C_D5_SAMPLES_ACCEPTANCE.md`。

- 两套样例在 Windows 桌面用 Python 3.13.11 + ngspice-47 重新回归，均 `PASS`：RC 低通 719 点、最大偏差 0.000398 V；二极管整流 6008 点、最大偏差 0.093940 V；命令退出码 0。
- 忽略行尾差异后，两套 `.xsch` 与 `expected.json` 无实际内容改动，既有预期值继续有效。证据归档到 `docs/evidence/c-d5/verify-samples.log` 与 `docs/evidence/c-d5/samples-sha256.txt`。
- B4 版本过高补测通过：修正 `aa start` 的 JSON 引号传递后，日志能把 `io.qt.appArgsJson` 与 `future-version.xsch` 唯一关联，界面显示拒绝提示且进程保持存活。B4 在验收表改判为通过。
- D5「应用自身可写目录读写」已通过，**按组长意见重做**。上一版把 `open()`/`saveAs()` 在 OHOS 下强制改为 Qt 非原生对话框，虽能进私有目录，但去掉了系统选择器入口。现改为两个入口并存：`Open...`/`Save as...` 仍走系统选择器（外部工程与共享位置），新增 `Open from App Storage...`/`Save as to App Storage...` 走 Qt 对话框（私有 `files` 目录）；`saveAs` 抽出 `saveAsTo(bool)` 共用实现。
- 最终 HAP（SHA-256 `e18dea274b17489dc0331236aa8a1befe5751af9cc3c837c8169e68f9c49a756`，32,047,426 字节）在模拟器内验证：系统选择器打开共享目录外部工程 `rc-lowpass-d5.xsch`、另存到共享位置；私有目录另存**新副本** `rc-lowpass-d5.xsch`（14:20，3575 字节，SHA-256 `c1f46aeb…`），结束进程重启（PID 2885→7213）后经应用存储入口重新打开，内容完整。证据见 `docs/evidence/c-d5/d5-p1-*.jpeg`、`d5-p2-*.jpeg` 与 `d5-p2-file-check.log`。
- 上一版的私有目录写入记录（11:30）早于其所测 HAP（11:46 生成、11:47 安装），已按组长 P2 意见弃用，不再作为结论依据。

## D6 进展（2026-11-29）

D6 计划项「确认两个样例的预期结果」已完成。按周末轻量核对的定位，本轮只做文档确认，未重跑仿真、未改 `expected.json`、未动源码。完整记录见 `docs/MEMBER_C_D6_SAMPLE_EXPECTATIONS.md`。

### 已完成

- **8 个检查点逐一定义并确认**：RC 5 点（0.5 / 2.003 / 4.003 / 6.003 / 7.0 ms）、整流 3 点（30 / 40 / 50 ms），数值与容差与 `expected.json` 完全一致，并与 D5 实测逐行对照（RC 最大偏差 0.000398 V、整流 0.093940 V，全部在容差内）。
- **澄清 RC 的读数易误点**：τ = R·C = 1 ms，但脉冲在 t = 1 ms 才起跳，检查点是绝对时刻；2.003 ms 处期望 3.165195 V 而非 4.32 V，与 τ 自洽。闭式解形式取自 `tests/simulation/check_rc.py:68-83`。
- **独立性与交叉验证分级登记**：RC 有闭式解独立复算 + 成员 B 三份 RAW（719 点、`max voltage difference 0 V`）交叉验证；整流只有 ngspice-47 单一来源，属同源验证。
- **输入未被改动**：4 个输入文件 SHA-256 与 D5 归档 4/4 一致，见 `docs/evidence/c-d6/d6-input-hashes.log`。
- **验收表 C3/C5 预期改为可判定**：C3 换成 5 个检查点；C5 保留三点电压检查，并**单列纹波检查**——稳态完整周期 `t ∈ [40, 60] ms` 内 `max(v(out)) − min(v(out))`（50 Hz、`tstop=60 ms`）。纹波基准与容差待确认，故 C5 仍标为`待验`。三点电压受 0.3 V 容差限制无法代表纹波（恒定 9.0 V 也能通过），因此不能用它代替纹波项——此点按组长评审意见修正。

### 结论边界

- C3、C5 **状态仍为待验**：预期值已可判定，但 HAP 内的仿真入口与包内 ngspice 由成员 B 负责，本轮没有应用内波形证据。
- 整流的独立数值来源仍是缺口，需第二种实现或独立模型求解；当前 0.3 V 容差吸收了约 0.094 V 同源漂移。
- 与成员 B 的口径差异已在 D6 记录 §5 写明：C 取最近采样点（容差 0.01 V）、B 取线性插值（容差 3 mV），同一检查点会得到两个不同实测值，引用时需注明方法。
- `verify_samples.py` 仍未接入 CI，预期值目前靠人工留证。

## D7 进展（2026-11-30）

D7 计划项「回归保存、退出、重启和打开」已在 D5 final HAP `e18dea27…` 上完成。完整记录见 `docs/MEMBER_C_D7_SAVE_RESTART_REGRESSION.md`。

### 已完成

- 保存闭环通过：从已打开的 `rc-lowpass-d7.xsch` 执行 `File > Save as to App Storage...`，在私有目录写出新副本 `rc-lowpass-d7-save.xsch`，路径 `/data/app/el2/100/base/com.caneda.desktop/files/rc-lowpass-d7-save.xsch`，3575 字节，退出前 SHA-256 `c1f46aeb…`。
- 退出/重启/打开闭环通过：另存后制造未保存修改，`File > Quit` 选择 `Do not Save`，PID 20756 退出；`aa start` 重启为 PID 5313，再通过 `File > Open from App Storage...` 重开 `rc-lowpass-d7-save.xsch`，标题无 `*`，属性文字完整，SHA-256 仍为 `c1f46aeb…`。
- **安装后重跑（按 P2 复审意见）**：15:59 的安装核对晚于上述 14:47 的保存，故在同一 `:5555` 实例、安装之后重跑一次。17:34 另存新副本 `diode-rectifier.xsch`（4375 字节），PID 3306 退出→重启 3856，经应用存储入口重开，退出前后 SHA-256 均为 `c38acf1c…`。见 D7 记录 §2.1 与 `docs/evidence/c-d7/d7-postinstall-run.log`。
- 截图已重新以 `hdc file recv` 二进制导出，11 张 `.png` 均通过 PIL 打开与 `verify()` 校验；旧的 12 张损坏截图已删除，不再被文档引用。
- A4、A5、D5、C1 增补 D7 保存/退出/重启/重开证据；A7/A8 与 C3–C6 写明本轮边界。
- 候选 HAP `1c189d52…`（34,046,589 字节）已定位在 `D:\dsh_project\qt-harmonyos\official-build\stage\entry\build\default\outputs\default\entry-default-unsigned.hap`，但本轮**未安装、未测试**，在环境表与 HAP 核对日志中登记为「已定位，未安装、未测试」，不登记为可用基线。

### 结论边界

- A3 / C2 仍为 `待验`：属性对话框曾打开，但 `2k` 被误输入到 Search 过滤框而非 R 值单元格；后续尝试未命中有效编辑入口，未形成覆盖保存闭环。另存新副本不能替代属性修改与覆盖保存。
- C3–C6 未执行。本轮 HAP 不含 ngspice，不声称任何仿真通过。
- A7 目录残留核验、A8 写入失败路径与 C-D4-01 重复空错误框未在本轮复现或修复；D1 干净安装待候选包阶段执行。
- 当前截图下元件符号渲染较淡，D7 不新增图形渲染通过结论，C1 仍以 D3 证据为准。

## D8 进展（2026-12-01）

D8 计划项「接通示例工程和资源路径」已完成。完整记录见 `docs/MEMBER_C_D8_EXAMPLES_RESOURCES.md`。

### 已完成

- **示例入口改为包内资源**：`helpExamples()` 原本只打开 `https://github.com/Caneda/Examples`，鸿蒙包里随附的样例完全没被用上。现改为递归枚举 `Caneda::examplesDirectory()` 下的 `*.xsch`，用 `QInputDialog` 选一个直接打开；枚举为空时保留原网页兜底。
- **新增 `EXAMPLESDIR`**：`CMakeLists.txt` 定义 `share/caneda/samples/`，`config.h.cmake` 生成 `EXAMPLESDIR`，`global.h/.cpp` 新增 `examplesDirectory()`（与 `libDirectory()` 同构）。编译期烘入值为 `/data/storage/el1/bundle/entry/resources/resfile/share/caneda/samples/`，与 `build_caneda_hap.ps1` 的资源布局一致。
- **设备验证通过**（HAP `646FA3FB…`，34,057,212 字节，已 rebase 到当前 main，干净安装）：`Help > Example circuits...` 列出 `diode-rectifier/diode-rectifier.xsch` 与 `rc-lowpass/rc-lowpass.xsch`；两套样例都通过该入口打开，符号与属性完整渲染，元件库分组正常。证据：`docs/evidence/c-d8/d8-01…08.png`、`d8-examples-run.log` 与 `d8-fix-round2-run.log`。
- 验收表新增 D6「示例工程与资源路径」并登记通过；环境表增加 D8 包记录。

### 复审修订（同日）

- **空路径保护**：`examplesDirectory()` 在 `canonicalPath()` 为空时返回空串。原写法会把空路径拼成 `/`，`helpExamples()` 随即在 UI 线程递归扫描根目录。用只删掉 `samples/` 的变体包（`6186DFB3…`，`libcaneda.so` 与正式包逐字节相同）实测：示例入口拉起 `github.com/Caneda/Examples`，关闭浏览器后应用仍为同一 PID 且菜单立即响应。
- **二极管整流样例补证**：同一修正包内从 `Help > Example circuits...` 打开 `diode-rectifier.xsch`，`V1`/`D1`/`R1`/`C1`/`Sim1` 与属性值全部以符号渲染，证据补进 D6 行。
- **两个现象分开登记**：覆盖安装造成的空符号归因于旧 `QSettings` 的 `libraries/schematic`（已确认）；同一会话中示例退化为网页的**原因标为待确认**——当时那份包的 `samples/` 4 个条目齐全、`libcaneda.so` 烘入路径与修正包一致，且安装后 bundle 目录对 `hdc shell` 不可读，现有材料不足以定位。

### 结论边界

- 本轮只验证示例入口与资源路径解析，**未在 HAP 内运行仿真**，C3/C5 仍为 `待验`。
- **发现一条升级风险**：`hdc install -r` 覆盖安装会保留旧 `QSettings` 里的 `libraries/schematic` 绝对路径；安装前缀变化后库加载失败，表现为元件只显示空框、元件树几乎为空。干净安装（先卸载）后恢复正常。该问题与 R5 相关但性质不同（R5 是打包路径，本次是升级遗留设置），建议在发布说明或设置迁移中处理。
- 同一会话里**示例入口也退化为网页**，但该现象与 `QSettings` 无关（示例读编译期 `EXAMPLESDIR`），原因**待确认**：当时那份包 `samples/` 条目齐全、烘入路径与修正包一致，安装后 bundle 目录对 `hdc shell` 不可读，无法进一步核对。该现象不作为任何通过依据。
- 无 `samples/` 的兜底分支已用变体包装机验证（回退网页、应用不卡死）；桌面构建（未安装 `samples`）未单独回归。

## D9 进展（2026-12-02）

D9 计划项「验证完整 RC 流程」已通过（复审后复测）。完整记录见 `docs/MEMBER_C_D9_RC_FLOW.md`。

### 已完成

- **自建带仿真后端调试包**：`Tools > Simulate` 依赖 B 的 `CANEDA_EMBEDDED_NGSPICE` 与编译期 `-DCANEDA_NGSPICE_STAGE`，仓库里没有现成 x86_64 OHOS `libngspice.so`。按 `scripts/ohos/build-ngspice.sh` 重建共享库（8,637,272 字节，`AF8D07F3…`）。构建机需三处适配（msys 缺 `/bin`、SDK 路径含空格、`config.status libtool` 未生成），均未改动仓库脚本。
- **复测包**：源码提交 `29f3a426`（main，含 #34 的 RAW 导出），HAP `03B9616E…`（41,479,908 字节，17:18 干净安装）。首轮包 `F86B2C6E…`（源码 `95ffd45d`，不含 #34）作废。
- **完整链路**：打开包内未修改的 `rc-lowpass.xsch` → `Tools > Simulate` → 波形 → 网表（仅 `CC1/RR1/VV1`）→ 日志（ngspice-47，719 行，无 `singular matrix`）→ 波形标签 `File > Save as to App Storage...` 取回 `result.raw`（53,379 字节）。
- **C3 五点通过**：基于取回的 RAW 按 `expected.json` 核对，最大偏差 0.000398 V（2.003 ms），与桌面基线同组偏差一致；验收表 C3 改判通过，环境表新增 D9-b 包。

### 结论边界

- 首轮 D9-a 的问题（网表多出 `XX1 1 2 3 4 5 CMOS_XNOR`、截图读数与表格错位）已定位为操作与留证问题：样例文件逐字节一致且不含 `XNOR`，是布局时误点元件树把 XNOR 插入了原理图；截图取在光标落点之前。复测全程只点菜单/标签/对话框，两个问题都不再出现。
- 本包源码为 `main 29f3a426`，**仍不是组长 D9 的统一 Alpha 包**；Alpha 包到位后需复跑同一流程。
- C5（整流仿真）、C6（仿真失败恢复）仍未执行，按计划分别在 D10、D11 处理。

## D10 进展（2026-12-03）

D10 计划项「跑整流样例及损坏文件用例」已完成。完整记录见 `docs/MEMBER_C_D10_RECTIFIER_CORRUPT.md`。

### 已完成

- **调试包**：在 D9-b 包 `03B9616E…` 基础上仅追加 `testcases/` 下 7 个负例文件重打包为 `A2431C30…`（41,483,746 字节，`libcaneda.so` 与 D9-b 逐字节相同）；模拟器实例本轮为 `127.0.0.1:5557`。
- **C4 通过**：包内整流样例打开，`V1/D1/R1/C1/Sim1` 与 `in`/`out`、地符号均正确。
- **C5 部分通过**：整流仿真产出 6008 点 RAW（452,775 字节），三点电压 9.158440 / 8.965638 / 9.158440 V，偏差 0.093940 / 0.077238 / 0.093940 V（容差 0.3 V）；纹波 `[40,60] ms` 测得 0.361087 V，与样例说明的 0.36 V 一致，但纹波基准与容差仍待确认。
- **B1–B7 重跑**：解析类四例提示与 D4 一致，B5/B6 分别跳过未知元件与缺库符号；**B7 改判通过**——带包内 ngspice 后仿真完成，网表只有 `CC1/RR1/VV1`，悬空线段未生成节点。四类解析错误的截图中存在逐字节相同的情况，逐用例路径由启动日志绑定。

### 结论边界

- C5 的纹波判定需要组长确认基准与容差；B6 仍是"库缺失仅写日志、界面无提示"的既有缺陷（C-D4-02）。
- 本包是 C 自建调试包，不是组长 D9 的统一 Alpha 包；Alpha 包到位后需复跑 C4/C5 与 B1–B7。
- B1/B2、B3/B4 弹窗文本相同，归档只保留各一张截图并附路径对照日志，避免重复截图被当成独立证据。

## D11 进展（2026-12-04）

D11 计划项「验证保存失败和取消提示」已完成。完整记录见 `docs/MEMBER_C_D11_SAVE_FAILURE_CANCEL.md`。

### 已完成

- **A6 通过**：在 D10 包 `A2431C30…` 上打开包内只读样例执行 `File > Save`，弹出 `Error / Cannot save document!`，关闭后进程 PID 19988 未重启。
- **A7 通过（应用存储对话框）**：`Save as to App Storage...` 取消后标题仍无 `*`、画布与标签页不变；私有目录 `…/files` 的列表在取消前后逐行相同（`diff` 无输出），补上了 D4 无法核验的"无残留文件"。
- **A8 仍为部分通过**：重复空错误框（标题为路径、正文为空，C-D4-01）在当前包上复现；关闭后应用可继续操作并另存 `rc-lowpass.xsch`（3575 字节，SHA-256 `c1f46aeb…`）成功；**编辑恢复未单独验证**（失败后未修改元件参数）。

### 结论边界

- A8 的写入/关闭失败分支（`stream << text` / `file.close()` 失败）仍需磁盘满或目标被替换，未构造；判据承接 D2-8。
- 系统文件选择器的共享媒体目录对 shell 不可读，A7 的媒体目录残留仍无法做目录级核验。
- 被测包是 C 自建的 D10 调试包，不是组长 D9 的统一 Alpha 包；Alpha 到位后需复跑 A6/A7 与 A8 的打开失败分支。

## D12 进展（2026-12-05）

D12 计划项「起草商店文案与开源清单」已产出初稿。完整记录见 `docs/MEMBER_C_D12_STORE_MATERIALS.md`。

### 已完成

- **开源清单**（`docs/OPEN_SOURCE_NOTICES.md`）：从被测 HAP 解包清点 15 个入包 `.so`，逐项登记版本与许可证。确认三点：ngspice 为混合许可证（KLU/numparam 仍为 LGPLv2，虽已关闭 XSPICE/OSDI）；Qt/Qwt/libc++ 的许可证全文未入包（LGPLv3 与 Apache-2.0 的分发缺口，已列待办）；包内现只有 `COPYING` 与 `NGSPICE-COPYING` 两份许可证文件。
- **商店文案**（`docs/STORE_LISTING_DRAFT.md`）：应用信息、描述、已验证功能（只写验收表已留证的行为）、18 项权限逐项说明、已知限制、许可证摘要、截图候选。
- **权限清点**：包内 `module.json` 共 18 项权限，其中 13 项来自 Qt Stage 模板默认值（相机、麦克风、定位、蓝牙、陀螺仪等），本应用功能不依赖；建议提审前裁剪，本轮未改模板。

### 结论边界

- 两份材料均为初稿，待组长复核；未改代码、未改打包脚本、未重新构建。
- 按复审意见收窄三处：首发分发范围写 **PC/2in1**（平板仅记为包体仍有声明、分发与验证待确认）；发布主体留给组长按 AGC 实际填写；取消保存的结论限定到「应用存储另存对话框」，系统选择器的共享媒体目录残留仍标未核验。
- **LGPL 合规不下结论**：Qt 拟按 LGPL-3.0-only（待确认），「动态链接即满足库替换要求」改为待核实；许可证入包、源码获取说明与修改版 Qt 替换/重打包验证都安排在正式候选包阶段（清单 §3.4 已列四项途径）。
- Qt 内部随 `libQt5Core/Gui` 编译的第三方库未逐项展开（Qt 侧通常统一声明）；OpenSSL 只有头文件未随包分发。
- 商店截图整理归成员 A、仿真日志说明归成员 B；文案只引用现有证据截图作为候选。
- 正式签名包出包后需重新解包核对清单，尤其确认 `libngspice.so` 仍是关闭 XSPICE/OSDI 的构建。
