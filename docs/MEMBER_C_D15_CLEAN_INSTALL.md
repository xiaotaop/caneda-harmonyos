# 成员 C · D15 干净安装回归与复测

- 日期：2026-12-08
- 分支：`feature/c-d15-clean-install`
- 计划项：D15「执行干净安装回归」（组长 D14 冻结文档中成员 C 的分工：D1 干净安装，复测新建保存、覆盖保存、R1 改 2 kΩ 后另存并重开，以及缺库与保存失败；配合 B 核对 C6）
- 结论：**自建包的干净安装与启动通过；统一候选 HAP 的 D1 仍待复测；A8 缺陷复现（本次观察、待补证）；A1 / A3 未完成（应用存储另存确认路径不可触发，本次观察、待补证）；C2 系统另存路径待补证；B6 / C6 未执行。**

## 1. 被测包与基线（重要限定）

| 项目 | 值 |
|---|---|
| 构建基线 | `c1f8217c05e5e6fc35f7a9672a7cda219cdb7f1b`（`release/harmony-first` 的 **D15 发布冻结基线**，见 #51） |
| HAP | `entry-default-unsigned.hap`，41,484,372 字节，SHA-256 `603497980BB039A976C0D72503285A93AD89225E68DC5BA0C06F6F444E627942` |
| 构建 | `platform/harmonyos/build_caneda_hap.ps1 -NgspiceStage <stage>`，成员 C 从冻结基线 tarball 构建 |
| 设备 | DevEco Studio 模拟器 `127.0.0.1:5557`，HarmonyOS 7.0.0.107 / API 26 / x86_64 / 2in1 |

**本包不是组长候选 HAP。** 组长的 D15 分工是「从冻结提交构建 HAP 并向三位成员提供同一份 HAP」，
但截至本轮记录该 HAP 尚未提供（仓库无 D15 文档；本机 `official-build` 仍是 11/28 的 `1c189d52…`）。
本轮使用成员 C 从**同一冻结基线**自建的包：同源同基线，但**不是同一份 HAP**。
三人「同一候选 HAP」的回归需在组长提供 HAP 后重做。

包内不含 `testcases/`（`build_caneda_hap.ps1` 不打包负例文件，仅成员 C 的 D10 变体包追加过）。

## 2. D1 干净安装回归：自建包通过，统一候选 HAP 待复测

| 步骤 | 结果 |
|---|---|
| 卸载 | `bm uninstall -n com.caneda.desktop` → `uninstall bundle successfully.` |
| 卸载后核对 | `bm dump -a \| grep -ci caneda` → **0**；`/data/app/el2/100/base/com.caneda.desktop` 与 `/data/app/el1/bundle/public/com.caneda.desktop` 均 `No such file or directory` |
| 安装 | `hdc install -r` → `install bundle successfully.` / `AppMod finish` |
| 包信息 | `uid=20020050`、`hapPath=/data/app/el1/bundle/public/com.caneda.desktop/entry.hap` |
| 启动 | `aa start -a QAbility` → 进程存活 |
| 库加载 | 元件树显示 `Active / CMOS / Measurement / Miscellaneous` 分组 |
| 示例入口 | `Help > Example circuits...` 弹出应用自身对话框，列出两套样例，**未回退网页** |

结论：干净安装后库树与示例列表均正常，D8 记录的「`hdc install -r` 覆盖安装保留旧 `QSettings` 导致元件空框、
示例回退网页」在干净安装下**不复现**。

**口径拆分（按组长意见）**：

- **统一候选 HAP 的 D1：待复测**——组长候选 HAP 尚未提供，验收表 D1 行保持待复测；
- **自建包 `60349798…` 的干净安装与启动：单独记录为通过**——验收表新增 D1（自建包）行。

证据：[启动](evidence/c-d15/d15-01-clean-install-launch.png) · [示例对话框（diode-rectifier）](evidence/c-d15/d15-02-examples-listed.png) · [示例对话框（rc-lowpass）](evidence/c-d15/d15-03-example-picker-rc.png) · [运行记录](evidence/c-d15/d15-clean-install-run.log)

**截图逐张内容说明**（供复核；每条只写图中可直接确认的标志）：

| 文件 | 图中可确认的内容 |
|---|---|
| `d15-01-clean-install-launch.png` | 主窗口标题 `Untitled - Caneda`；左侧元件树 `Active / CMOS / Measurement / Miscellaneous` 分组；中央为「是否将应用自动添加至桌面？」系统弹窗 |
| `d15-02-examples-listed.png` | `Example circuits` 对话框，下拉框当前项为 `diode-rectifier/diode-rectifier.xsch`；下拉框未展开 |
| `d15-03-example-picker-rc.png` | `Example circuits` 对话框，下拉框当前项为 `rc-lowpass/rc-lowpass.xsch`；主窗口标题仍为 `Untitled - Caneda`，画布为空——这是选择框，不是已打开的 RC 画布 |
| `d15-04-rc-canvas-1k.png` | 标题 `rc-lowpass.xsch`（无 `*`）；画布 `R = 1k`、`C = 1u`、`V1`（`PW=20m / V1=0 / V2=5 / per=40m`）、`Sim1 tstep=10u tstop=7m`；无属性面板——样例已打开，但 R1 仍为 1k |
| `d15-05-file-menu-sim-completed.png` | `File` 菜单展开；画布 `R = 1k`；顶部横幅 `Simulation completed. Use Tools > View circuit simulation to view the result.`；**无错误对话框** |
| `d15-07-empty-window.png` | 空白 `Caneda` 主窗口，无文档标签、无画布，**无仿真完成提示** |
| `d15-08-tools-menu.png` | `Tools` 菜单展开（`Edit circuit schematic`、`Edit circuit symbol`、`Simulate`、`View circuit simulation`、`View simulation log` 等）；**无日志文本** |
| `d15-09-sim-completed-banner.png` | 画布 `R = 1k`，顶部横幅 `Simulation completed. Use Tools > View circuit simulation to view the result.`；**无 `Save File` 对话框** |
| `d15-10-file-menu.png` | `File` 菜单展开（`Save as...`、`Save as to App Storage...` 等）；画布 `R = 1k`；**无系统文件选择器** |
| `d15-11-rc-canvas-1k.png` | 标题 `rc-lowpass.xsch`（无 `*`）；画布 `R = 1k`；**无属性面板，未显示 2k** |

> **逐张核对结论**：现有截图只能直接支持「干净安装后启动」「示例对话框」「RC 样例以 1k 打开」「仿真完成横幅」「File/Tools 菜单」这些画面。`d15-02` 与 `d15-03` 分别显示 `diode-rectifier` 与 `rc-lowpass` 两个条目，可支持示例列表含两套样例。以下结果**没有对应截图，按「本次观察、待补证」处理**：R1 由 1k 改为 2k 后的画布与属性面板、A8 两个错误框同屏、仿真日志中的 RAW 路径与 719 点、`Save File` 对话框确认路径受阻、系统另存后重开读到 `R = 2k`。旧文件名已按实际画面重命名（`d15-03`…`d15-11`）；上一版「已替换为对应证据」的说法撤回。

## 3. 属性修改可行性：修正 D13 的结论

D13 把 A3 / C2 归为「环境阻塞：属性值输入受模拟器输入法授权页阻断」。**本轮记录该阻塞可绕过（本次观察、待补证）**：

- `uinput -K -t "2k"`（文本注入）**无效**；
- **逐键注入**有效：`KEY_BACKSPACE`(14)×2 清空 → `KEY_2`(3) → `KEY_K`(37) → `KEY_ENTER`(28) 提交。

实测属性对话框中 R1 的 `R` 由 `1k` 改为 `2k`，确定后画布显示 `R1 2k`、标题出现 `*`（本次观察）。
文件对话框的文件名同样可用键码输入（本次观察、待补证）。

因此 **A3 / C2 的阻塞类型应从「属性输入被环境阻断」改为「属性编辑可执行」（本次观察）**；但 C2 的「改值 → 保存 → 重开」闭环仍待补证。D13 记录与验收表相应条目需修订。

> 证据状态：**本次观察、待补证**。现有 `d15-04-rc-canvas-1k.png` 是改值前的画面（`R = 1k`、标题无 `*`），不能作为改值证据；需补改值后的画布或属性面板截图。

## 4. A8 保存失败复测：缺陷仍存在

对包内只读样例执行 `File > Save`：

1. 弹出 `Error / Cannot save document!`；
2. **同时**出现第二个错误框：标题为文件路径，正文为空，仅一个 `OK`。

两个对话框**同时在屏**（重复框叠在首个之上），单张截图即可完整呈现 C-D4-01。

> 证据状态：**本次观察、待补证**。现有 `d15-05-file-menu-sim-completed.png` 实际是 File 菜单与仿真完成横幅，未拍到两个错误框；需补 A8 双框截图。C-D4-01 的历史记录见 [D4 记录](MEMBER_C_D4_WRITE_CANCEL_CORRUPT.md)。

## 5. 未完成项与阻塞

### 5.1 「另存到应用存储」对话框无法确认（阻塞 A1 / A3；C2 系统另存路径待补证）

对话框可正常打开（目录为应用存储，列表可见 `simulations`），文件名预填 `rc-lowpass.xsch`，
文件名框**可用逐键注入修改**。但确认路径无法触发：

| 尝试 | 结果 |
|---|---|
| 点击 Save（(1665,1300)、(1700,1310)，经坐标网格校准） | 无变化 |
| 文件名框聚焦后按 Enter | 无变化 |
| Tab 移焦至按钮行后按 Space | 无变化 |
| 按 ESC | **对话框关闭**（按键可达） |
| 键码注入文件名 | **生效** |

即对话框接受「取消」与文本输入，但不接受「确认」。**本会话无法完成应用存储另存**，
A1（新建保存）、A3（覆盖保存）**本轮未能验证**。

> 证据状态：**本次观察、待补证**。现有 `d15-09-sim-completed-banner.png` 只显示仿真完成横幅，未拍到 `Save File` 对话框；需补对话框与确认无响应的截图或录屏。

**C2 系统另存路径：待补证。** 运行记录里记录了 `File > Save as...`（系统选择器，保存至「下载」）→ 标题失去 `*` → `File > Open...` 选中该文件重开 → 读到 `R = 2k` 的操作；但现有 `d15-10-file-menu.png` 只显示 File 菜单，`d15-11-rc-canvas-1k.png` 的画布仍为 `R = 1k`，也没有可读的属性面板，**不能支撑「重开读到 R = 2k」**。因此 D15 自建包的 C2 记为**待补证**；组长在 D9 统一 Alpha 包上的同内容验证保留（见验收表 C2 与 [LEADER_D9_FILE_BRIDGE.md](LEADER_D9_FILE_BRIDGE.md)）。应用存储另存路径仍受阻；统一候选 HAP 上的 C2 待复测。

### 5.2 模拟器状态异常导致写入不可见（根因待查）

前半段出现「标题失去 `*`（保存被接受）但 `files/` 下无 `.xsch`，应用自身的「从应用存储打开」列表也为空」；
仿真报成功但整个 `/data/app` 下找不到运行目录。

**对照测试**：同一模拟器状态下，**D14 包（12-07 曾成功写入 `files/result.raw`）同样写不进去**。
据此只能说明两包在同一状态下都出现写入不可见，**不能判断是否为冻结基线的代码回归**。
重启模拟器后仿真写入**恢复过一次**，本轮后期**再次出现不可见**；**根因待查**。

三个运行目录对应的包体与轮次见运行记录 §4.2 的对照表（`run-WAAtnQ` / `run-okUrdt` / `run-BqCElh`）。

> 证据状态：仿真完成横幅见 `d15-09-sim-completed-banner.png`；**RAW 路径与 719 点为本次观察、待补证**（现有 `d15-08-tools-menu.png` 实际是 Tools 菜单，未拍到日志）。

### 5.3 B6 缺库符号：未执行

本包不含 `testcases/`，缺库负例 `missing-library.xsch` 未随包；应用沙箱对 shell 只读，无法从宿主注入。
**B6 本轮未执行。** 若需在候选包上复测，建议由组长在候选包中一并打包 `tests/files/corrupt/`。

### 5.4 C6 仿真失败后恢复：未执行

需配合成员 B 构造仿真失败并核对失败后的编辑、保存与恢复；本轮未安排。

## 6. 结论边界

- **D1 通过**限本包（成员 C 自建，非组长候选 HAP）。
- **A1 / A3 未完成**：原因是本会话「另存到应用存储」对话框确认路径不可触发，**不构成对应用保存功能的否定结论**；
  D5 / D7 曾在旧包上验证过原理图另存到应用存储。该阻塞为**本次观察、待补证**（无对应截图）。
- **C2 系统另存路径待补证**：运行记录记录了保存后重开读到 `R = 2k` 的操作，但现有 `d15-10` / `d15-11` 只显示 File 菜单与 `R = 1k` 画布，**不能作为 C2 通过证据**。组长在 D9 统一 Alpha 包上的同内容验证保留。**应用存储另存路径仍未验证**；统一候选 HAP 上的 C2 仍待复测。
- **A8 缺陷（C-D4-01）仍在**（本轮观察、待补证，无对应截图），未修复。
- **B6 / C6 未执行**，分别因负例未随包、需配合 B。
- D13 中「属性输入被环境阻断」的结论**需修订**：逐键注入可修改 R1（本次观察、待补证）。
- **写入不可见：两包均有，重启后恢复过一次、随后复现，根因待查**（见 §5.2 与运行记录 §4.2 的三轮对照）。本轮不作「已规避」或「非代码回归」的定论。

## 7. 本次归档

| 文件 | 实际内容 / 用途 |
|---|---|
| `docs/MEMBER_C_D15_CLEAN_INSTALL.md` | 本记录 |
| `docs/evidence/c-d15/d15-clean-install-run.log` | 安装、属性修改、A8、阻塞与对照测试的完整文字记录 |
| `docs/evidence/c-d15/d15-01-clean-install-launch.png` | 干净安装后启动（含桌面图标系统弹窗） |
| `docs/evidence/c-d15/d15-02-examples-listed.png` | 示例对话框，下拉框当前 `diode-rectifier` |
| `docs/evidence/c-d15/d15-03-example-picker-rc.png` | 示例对话框，下拉框当前 `rc-lowpass`（不是已打开的 RC 画布） |
| `docs/evidence/c-d15/d15-04-rc-canvas-1k.png` | RC 样例已打开，R = 1k（不是改值后的 2k） |
| `docs/evidence/c-d15/d15-05-file-menu-sim-completed.png` | File 菜单与仿真完成横幅（不是 A8 双错误框） |
| `docs/evidence/c-d15/d15-07-empty-window.png` | 空白 Caneda 窗口（无仿真完成提示） |
| `docs/evidence/c-d15/d15-08-tools-menu.png` | Tools 菜单（不是仿真日志） |
| `docs/evidence/c-d15/d15-09-sim-completed-banner.png` | 仿真完成横幅（不是另存受阻对话框） |
| `docs/evidence/c-d15/d15-10-file-menu.png` | File 菜单（不是系统文件选择器） |
| `docs/evidence/c-d15/d15-11-rc-canvas-1k.png` | RC 画布 R = 1k（不是重开后的 2k 属性面板） |

> R1 改 2k、A8 双错误框、RAW 路径与 719 点、另存确认受阻、系统另存后重开读到 2k 目前**只有文字记录**，证据状态均为「本次观察、待补证」。
