# 成员 C · 首发验收表

每条记录包含构建号、测试环境、步骤、结果及截图或日志。本期没有真机，全部在 DevEco Studio 模拟器上验收；镜像无法覆盖的 PC 专属行为按未测记录。

**状态约定**：`待验` 未开始；`通过` 已留证；`部分通过` 核心路径已验证，但仍有明确边界或缺陷未满足完整预期；`待补证` 本次观察到结果，但缺少对应截图/日志/文件核验输出，暂不能判定通过；`失败` 有缺陷单；`未测` 环境不覆盖，需在记录里写原因。

## 环境

| 项目 | 值 | 记录人 | 日期 |
|---|---|---|---|
| HAP（D4） | `com.caneda.desktop` 1.0.0，SHA-256 `1eb50c2796ac9685d44f31c72bc575d6102da0df4b088c35598078b0827f0b19`，32,039,938 字节，未签名调试包。**仅用于** A4、A6、A7、A8、B1–B7、D4 | 成员 C | 2026-11-27 |
| HAP（D3） | `com.caneda.desktop` 1.0.0，SHA-256 `d5970a8bc0b13c662ca4ec8ad82460395b560838a4c6af0d4537bb4e3b353122`，32,028,826 字节，未签名调试包。**仅用于** A2、A5、C1、D2、D3 | 成员 C | 2026-11-26 |
| HAP（D5 final） | `com.caneda.desktop` 1.0.0，SHA-256 `e18dea274b17489dc0331236aa8a1befe5751af9cc3c837c8169e68f9c49a756`，32,047,426 字节，未签名调试包。保留系统选择器入口并新增应用存储入口后的重建包，**用于** A5（另存）、D3（文件选择回调）、D5、D7（2026-11-30 退出/重启/打开主链路） | 成员 C | 2026-11-28 |
| HAP（D15 自建） | `com.caneda.desktop` 1.0.0，SHA-256 `603497980BB039A976C0D72503285A93AD89225E68DC5BA0C06F6F444E627942`，41,484,372 字节，未签名调试包。源码 `c1f8217c`（`release/harmony-first` 的 **D15 发布冻结基线**，见 #51），带包内 `libngspice.so`。**成员 C 从同一冻结基线自建，不是组长候选 HAP**；包内不含 `testcases/`。**仅用于**自建包的干净安装与启动记录，**不作为统一候选 HAP 的 D1 依据** | 成员 C | 2026-12-08 |
| HAP（D14 Alpha） | `com.caneda.desktop` 1.0.0，SHA-256 `C3F7C734C8223C5F5A5DB698BDD5FAE97E1485381C5F9693C2FF16823BDD0E6E`，41,484,372 字节，未签名调试包。源码 `0a0df52c`（**成员 C 的 D14 Alpha 构建基线**，含 #39 快速插入焦点修复、#40 仿真中断残留波形修复），带包内 `libngspice.so`（ngspice 47 x86_64 OHOS）。**D15 发布冻结基线为 `release/harmony-first` 的 `c1f8217c`**（见 #51），`0a0df52c` 不是发布冻结基线。**用于** D14「同一 Alpha 包跑两套端到端流程」（C3 与 C5）。包内不含 `testcases/`。不是组长最终签名包 | 成员 C | 2026-12-07 |
| HAP（D10） | `com.caneda.desktop` 1.0.0，SHA-256 `A2431C30CD2944D01BE771A219624E58851D37A9A994C5BE1BB9640C07DAB32`，41,483,746 字节，未签名调试包。源码 `29f3a426`，在 D9-b 包基础上仅追加 `resources/resfile/share/caneda/testcases/` 下 7 个负例文件，`libcaneda.so` 与 D9-b 逐字节相同。**用于** C4、C5 与 B1–B7（D10）。不是组长 D9 的统一 Alpha 包 | 成员 C | 2026-12-03 |
| HAP（D9-b） | `com.caneda.desktop` 1.0.0，SHA-256 `03B9616EF3F44EF0C2F1E8B1B062722013E09705A841EEA17FCFF62FD85B8BFE`，41,479,908 字节，未签名调试包。源码提交 `29f3a426`（main，含 #34），带包内 `libngspice.so`（x86_64 OHOS 47，SHA-256 `AF8D07F3…`）。**用于** C3（完整 RC 流程），含 RAW 导出复测。不是组长 D9 的统一 Alpha 包 | 成员 C | 2026-12-02 |
| HAP（D9-a） | `com.caneda.desktop` 1.0.0，SHA-256 `F86B2C6E…`，41,469,876 字节，源码 `95ffd45d`（不含 #34）。首轮跑通但网表被误插入的库元件污染、截图与读数错位，**已作废**，仅保留问题记录（D9 记录 §6） | 成员 C | 2026-12-02 |
| HAP（D8） | `com.caneda.desktop` 1.0.0，SHA-256 `646FA3FBA7FB773C214AD43BEF5D7D26926AD8780F6B9956045B79FD9B5FE36A`，34,057,212 字节，未签名调试包（已 rebase 到当前 main）。新增 `EXAMPLESDIR` 与示例入口、并补 `examplesDirectory()` 空路径保护后的重建包，**用于** D6（示例工程与资源路径）。上一版 `A545F60A…`（34,054,044 字节）缺空路径保护，已被本包替代 | 成员 C | 2026-12-01 |
| HAP（候选 1c189d52…） | 计划提到的候选包，SHA-256 `1c189d52ce0e5c4a2d19ac665b8587632c6bf569baa0c0e39287d4a818d2c7ce`，34,046,589 字节。已定位在 `D:\dsh_project\qt-harmonyos\official-build\stage\entry\build\default\outputs\default\entry-default-unsigned.hap`，**本轮未安装、未测试**，不登记为可用基线 | 成员 C | 2026-11-30 |
| Qt for HarmonyOS | 5.15.16，源码标签 `4af606551a1ca1f91869284eb13650b2204d7161`，x86_64 交叉构建 | 成员 C | 2026-11-26 |
| Qwt | 6.1.6，x86_64 交叉构建，源码 SHA-256 `99460d31c115ee4117b0175d885f47c2c590d784206f09815dc058fbe5ede1f6` | 成员 C | 2026-11-26 |
| 模拟器镜像 / API / ABI | HarmonyOS 7.0.0.107，API 26，x86_64，2in1（MateBook Pro） | 成员 C | 2026-11-24 |
| 模拟器版本 / hdc | Emulator 26.0.0.400 / hdc 3.2.0f | 成员 C | 2026-11-24 |
| 桌面 ngspice 版本 | ngspice-47 | 成员 C | 2026-11-24 |
| 样例校验脚本 | `tests/files/verify_samples.py` | 成员 C | 2026-11-24 |

## A. 工程读写

| # | 用例 | 步骤 | 预期 | 状态 | 证据 |
|---|---|---|---|---|---|
| A1 | 新建并保存 | 新建原理图，放置元件，保存到应用可写目录 | 生成 `.xsch`，无错误提示 | 待验 | 本次未执行新建、放置元件并保存；D3 的保存来自打开既有 RC 样例后另存，不能作为 A1 证据，见 A5 与 `docs/MEMBER_C_D3_SAVE_REOPEN.md` §2 D3-3 |
| A2 | 保存后重开 | 关闭文档，重新打开 A5 另存的 RC 样例副本 | 元件、连线、属性值与保存前一致 | **通过**（D3 包） | 应用内实测（A5 另存副本）：标题栏、元件 R1=1k、C1=1u、脉冲源四参数与 Sim1 两条指令保存前后逐项一致。证据来自 **D3 包**（`d5970a8b`），D4 未复测本项。[08-reopened](evidence/c-d3/08-reopened.jpeg) |
| A3 | 覆盖保存 | 修改属性后再次保存，再重开 | 新值生效，旧值不残留 | 待验 | D7 尝试打开 R1 属性对话框，但把 `2k` 输入到搜索框而非 R 值单元格；后续坐标点击也未命中有效编辑入口。未执行有效覆盖保存，文件 SHA-256 前后均为 `c1f46aeb…`。另存新副本只证明 D5/D7 的保存重开链路，不能替代覆盖保存。见 [D7 记录](MEMBER_C_D7_SAVE_RESTART_REGRESSION.md) §3 · [尝试日志](evidence/c-d7/d7-ui-attempt.log) |
| A4 | 退出重启后打开 | 保存后退出应用，重启再打开 | 文件仍可打开，内容一致 | **通过** | D4 证据保留（PID 7621→12031）。D7 在 D5 final HAP 上补测：PID 20756 → 另存新副本后制造未保存修改 → `File > Quit` 选择 `Do not Save` → `pidof` 为空 → `aa start` 后 PID 5313 → 从应用存储入口重开 `rc-lowpass-d7-save.xsch`，标题无 `*`，属性文字完整，退出前后 SHA-256 均为 `c1f46aeb…`。[退出提示](evidence/c-d7/d7-05-quit-save-prompt.png) · [退出后](evidence/c-d7/d7-06-after-quit.png) · [重启后](evidence/c-d7/d7-07-restarted.png) · [重开结果](evidence/c-d7/d7-10-reopened-saved-copy.png) · [文件记录](evidence/c-d7/d7-save-after.log) · [D7 记录](MEMBER_C_D7_SAVE_RESTART_REGRESSION.md) §2；**安装后重跑**：PID 3306 退出→重启 3856，重开 `diode-rectifier.xsch` 内容完整、哈希不变（[重启后](evidence/c-d7/d7-postinstall-restarted.png) · [运行日志](evidence/c-d7/d7-postinstall-run.log) · §2.1） |
| A5 | 另存为 | 另存到不同路径，打开新文件 | 新文件可独立打开 | **通过**（D3 包 + D5 final HAP，D7 复测） | D3 包：另存后新文件出现在系统选择器并可独立打开（[04-save-as-dialog](evidence/c-d3/04-save-as-dialog.jpeg) · [07-open-dialog-saved-file](evidence/c-d3/07-open-dialog-saved-file.jpeg)）。D5 final HAP `e18dea27…`：`File > Save as...` 走系统保存对话框写入共享位置，`File > Save as to App Storage...` 写入应用私有目录并可重开。D7 在同一 HAP 上另存 `rc-lowpass-d7-save.xsch`（3575 字节），退出重启后从应用存储重新打开，SHA-256 `c1f46aeb…` 不变；**安装后重跑**：在 15:59 已核对安装的同一 `:5555` 实例上、安装之后于 17:34 另存 `diode-rectifier.xsch`（4375 字节），重启后哈希恒为 `c38acf1c…`。[另存对话框](evidence/c-d7/d7-02-saveas-dialog.png) · [重开结果](evidence/c-d7/d7-10-reopened-saved-copy.png) · [安装后重跑结果](evidence/c-d7/d7-postinstall-reopened.png) · [运行日志](evidence/c-d7/d7-postinstall-run.log) · [D7 记录 §2/§2.1](MEMBER_C_D7_SAVE_RESTART_REGRESSION.md) · [D5 记录 §4](MEMBER_C_D5_SAMPLES_ACCEPTANCE.md) |
| A6 | 只读/无权限路径 | 保存到不可写路径 | 有明确失败提示，应用不崩溃 | **通过** | D4：对包内只读路径保存弹出 `Cannot save document!`，关闭后进程存活；重复空框问题见 A8。D11 复测（D10 包 `A2431C30…`）：打开包内 RC 样例执行 `File > Save` 仍弹 `Error / Cannot save document!`，PID 19988 未重启。[D11 只读保存失败](evidence/c-d11/d11-a6-readonly-error.png) · [D4 只读保存失败](evidence/c-d4/a6-save-readonly.jpeg) · [D11 记录](MEMBER_C_D11_SAVE_FAILURE_CANCEL.md) §2 · [D4 记录](MEMBER_C_D4_WRITE_CANCEL_CORRUPT.md) |
| A7 | 保存取消 | 在文件对话框中取消 | 文档保持未修改状态，无残留文件 | **通过**（D11 应用存储对话框） | D4 已验证取消系统保存对话框后标题、标签页与画布不变、不崩溃，但共享媒体目录对 shell 不可读，残留项未核验。D11 用应用存储对话框补上目录级核验：取消后标题仍为 `rc-lowpass.xsch`（无 `*`），私有目录 `…/files` 的列表与取消前逐行相同（`diff` 无输出），无残留文件。系统选择器的媒体目录残留仍不可读，这条限制保持不变。[另存对话框](evidence/c-d11/d11-a7-saveas-dialog.png) · [取消后](evidence/c-d11/d11-a7-after-cancel.png) · [列表对比](evidence/c-d11/d11-a7-listing-diff.log) · [D11 记录](MEMBER_C_D11_SAVE_FAILURE_CANCEL.md) §3 · [D4 记录](MEMBER_C_D4_WRITE_CANCEL_CORRUPT.md) |
| A8 | 保存失败提示 | 构造写入失败（如磁盘满或路径失效） | 提示可读，可继续编辑 | **部分通过** | **已验证打开失败分支**：只读目标保存时 `QFile::open` 失败，首个 `Cannot save document!` 可读；关闭后又出现标题为文件路径、正文为空的重复错误框（C-D4-01）。D11 在同一包上复现该重复框，并确认失败后可继续操作并另存（**未做编辑，编辑恢复未单独验证**）：随后 `File > Save as to App Storage...` 写出 `rc-lowpass.xsch`（3575 字节，SHA-256 `c1f46aeb…`），进程未重启。**写入/关闭失败分支仍未验证**（需磁盘满或目标被替换），判据为提示可读、撤销栈不清空且文档仍标为已修改、原文件不被截断（承接 D2-8）。**D16 修复已设备复测**：移除 `FormatXmlSchematic::save()` / `FormatXmlSymbol::save()` 内部弹框，失败时回填 `QFile::errorString()`，由调用方只弹一次可读提示。2026-12-09 在 `127.0.0.1:15557` 上用 D16 HAP `3A2F84BC…` 复测（同一会话连续执行）：只出现 1 个 `Cannot save document: Permission denied`，关闭后无重复空框，失败后拖动 R1（标题出现 `*`），并经 `File > Save as to App Storage...` 打开应用自身 Qt `Save File` 对话框（bundle `com.caneda.desktop`）另存成功、标题失去 `*`；文件落盘 `/data/app/el2/100/base/com.caneda.desktop/files/rc-lowpass.xsch`，3,574 字节，SHA-256 `f9c4f36c…`（与未编辑副本 `c1f46aeb…` 不同，说明编辑已落盘）。**批量保存路径**的汇总提示仍为 `Could not save some files`；本次格式层改动移除了原先文件打开失败时的额外弹框，但汇总提示本身未改，本次未单独复测，不纳入「具体系统错误」结论。**C-D4-01 已修复**；A8 整体仍为部分通过，因写入/关闭失败分支未构造。[D16 复测记录](evidence/c-d16/d16-a8-retest.log) · [单框](evidence/c-d16/d16-02-save-failure-single-dialog.jpeg) · [关闭后无重复并显示编辑 `*`](evidence/c-d16/d16-03-after-dismiss-no-duplicate.jpeg) · [应用存储另存对话框](evidence/c-d16/d16-07-appstorage-save-dialog.jpeg) · [另存完成](evidence/c-d16/d16-08-appstorage-save-completed.jpeg) · [文件核验](evidence/c-d16/d16-09-appstorage-file-check.log) · [重复空框（历史）](evidence/c-d11/d11-a8-duplicate-empty.png) · [失败后另存成功（历史）](evidence/c-d11/d11-a8-save-after-failure.png) · [D11 记录](MEMBER_C_D11_SAVE_FAILURE_CANCEL.md) §4 · [D4 记录](MEMBER_C_D4_WRITE_CANCEL_CORRUPT.md) · [D16 修复记录](MEMBER_C_D16_FILE_FIX_MATERIALS.md) |

## B. 损坏与异常输入

| # | 用例 | 步骤 | 预期 | 状态 | 证据 |
|---|---|---|---|---|---|
| B1 | 空文件 | 打开 0 字节 `.xsch` | 报错并安全返回，不崩溃 | **通过** | 显示 `Premature end of document.`，关闭后应用继续可用。[空文件错误](evidence/c-d4/b1-empty-pkg.jpeg) |
| B2 | 截断 XML | 打开写到一半的 `.xsch` | 报错并安全返回 | **通过** | 显示 `Premature end of document.`，应用未崩溃。[截断 XML 错误](evidence/c-d4/b2-truncated.jpeg) |
| B3 | 非法根元素 | 根元素不是 `caneda` | 提示"不是 Caneda 文件" | **通过** | 显示 `Not a caneda file or probably malformatted file`。[非法根元素错误](evidence/c-d4/b3-wrong-root.jpeg) |
| B4 | 版本过高 | `version` 高于 0.4.0 | 拒绝打开并提示 | **通过** | 2026-11-28 补测：`io.qt.appArgsJson` 日志明确指向 `future-version.xsch`，界面显示 `Xml parse error / Not a caneda file or probably malformatted file`，进程 PID 6859 保持存活。[截图](evidence/c-d5/b4-future-version-d5.jpeg) · [日志](evidence/c-d5/b4-future-version-d5-hilog.log) · [D5 记录](MEMBER_C_D5_SAMPLES_ACCEPTANCE.md) |
| B5 | 未知元件 | 引用库中不存在的元件名 | 跳过该元件并告警，其余正常 | **通过** | 跳过 `NoSuchPart`，其余 `V1/R1/C1/Sim1` 正常显示；持久化日志记录 `Warning: Found unknown element "NoSuchPart" , skipping...`。D17 起与 B6 共用缺符号提示，打开时弹出 `Missing symbols`，该元件数据在保存时原样保留。[工程仍打开](evidence/c-d4/b5-unknown-component.jpeg) · [持久化日志](evidence/c-d4/b5-b6-b7-persist-hilog.log) |
| B6 | 缺库符号 | 库路径不可达 | 有明确提示，不崩溃；未编辑的缺库元件保存后数据不丢失，位号不被复用 | **通过**（D17 修复包） | 打开时弹出 `Missing symbols`，说明 `Voltage Source Pulse (library MissingLib was not found)`，其余元件正常显示；删除 R1 后保存/另存，V1 的符号名、库引用、标签与 `V1/V2/td/tr/tf/PW/per` 七项参数全部保留；新增电压源自动编号为 V2，恢复库后 V1/V2 重开正常。[警告](evidence/c-b6/b6-01-warning.jpeg) · [保存后 XML](evidence/c-b6/b6-after-save.xsch) · [两电压源](evidence/c-b6/b6-two-sources.xsch) · [恢复库重开](evidence/c-b6/b6-restored-library-open.jpeg) · [D17 记录](MEMBER_C_D17_B6_MISSING_LIBRARY.md) |
| B7 | 悬空连线 | 打开含未连接引脚的工程 | 正常打开，网表跳过未连接节点 | **通过**（D10 包） | D4 时因缺仿真后端被 `Missing simulator backend...` 拦截；D10 在带包内 ngspice 的包上重跑：工程打开、悬空线段可见，`Tools > Simulate` 完成，网表只有 `CC1/RR1/VV1`，悬空线段未生成节点。[打开](evidence/c-d10/d10-b7-dangling-wire.png) · [仿真完成](evidence/c-d10/d10-b7-simulated.png) · [网表](evidence/c-d10/d10-b7-netlist.png) · [D10 记录](MEMBER_C_D10_RECTIFIER_CORRUPT.md) §4 |

D10（2026-12-03）在带包内 ngspice 的 HAP `A2431C30…` 上重跑 B1–B7：B1/B2 均为 `Premature end of document.`，B3/B4 均为 `Not a caneda file or probably malformatted file`（B4 走 `checkVersion` 失败分支，提示与 B3 相同），B5/B6 打开后分别跳过未知元件与缺库符号，B7 改判通过。四类解析错误的截图存在逐字节相同的情况，逐用例的启动路径绑定见 [D10 路径对照日志](evidence/c-d10/d10-b-correlation.log)，完整结果见 [D10 记录](MEMBER_C_D10_RECTIFIER_CORRUPT.md) §4。

## C. 样例端到端

| # | 用例 | 步骤 | 预期 | 状态 | 证据 |
|---|---|---|---|---|---|
| C1 | RC 样例打开 | 打开 `tests/files/samples/rc-lowpass/rc-lowpass.xsch` | 4 个元件与连线正确显示 | **通过**（D3 包；D7 复测应用存储入口） | HAP 内实测：`in` 端口、`R1 = 1k`、`C1 = 1u`、脉冲源 `PW=20m / V1=0 / V2=5 / per=40m`、`Sim1 tstep=10u tstop=7m` 全部正确渲染。证据来自 **D3 包**（`d5970a8b`）。D7 在 D5 final HAP 上通过 `File > Open from App Storage...` 重开另存的 RC 样例副本 `rc-lowpass-d7-save.xsch`，标题无 `*`，属性文字完整；符号渲染较淡，不新增渲染通过结论。[02-open-rc-sample](evidence/c-d3/02-open-rc-sample.jpeg) · [D7 重开](evidence/c-d7/d7-10-reopened-saved-copy.png) · [D7 记录](MEMBER_C_D7_SAVE_RESTART_REGRESSION.md) §2 |
| C2 | RC 样例编辑 | 修改 R1 为 2 kΩ 后保存重开 | 值持久化。注意本用例把时间常数改为 2 ms，只用于验证读写，不作为 C3 的仿真输入 | **待补证**（D15 自建包，系统另存路径） | D7 未完成有效属性修改：`2k` 被误输入搜索框，未写入 R 值单元格；另存新副本不属于属性编辑，文件内容未形成“改值 → 保存 → 重开”闭环。见 [D7 记录](MEMBER_C_D7_SAVE_RESTART_REGRESSION.md) §3 · [尝试日志](evidence/c-d7/d7-ui-attempt.log) **组长 D9 Alpha 已验证同内容**：R1 改 2 kΩ → `Save as to App Storage...` 存为 `2026120202.xsch`（3577 字节）→ 退出重启（PID 4581→8756）→ `Open from App Storage...` 重开，宿主读回 XML 确认 `R=2000`，SHA-256 `A15D367D…` 三处一致，重开后再仿真写出 `result.raw`、719 点。成员 C 的待验项保留，**最新候选 HAP 上需复跑**。[LEADER_D9_FILE_BRIDGE.md](LEADER_D9_FILE_BRIDGE.md) **D15 自建包系统另存路径待补证**：运行记录有 `File > Save as...` 保存到共享媒体后用 `File > Open...` 重开并读到 `R = 2k` 的文字记录，但现有 [d15-10](evidence/c-d15/d15-10-file-menu.png) 仅显示 File 菜单、[d15-11](evidence/c-d15/d15-11-rc-canvas-1k.png) 画布仍为 `R = 1k`，没有可读的属性面板，**不能作为通过证据**；D15 自建包的 C2 记为**待补证**。应用存储另存路径仍未验证（确认路径不可触发）；统一候选 HAP 上的 C2 仍待复测。 |
| C3 | RC 样例仿真 | 重新打开**未修改**的 `rc-lowpass.xsch`（不要沿用 C2 改过 R1 的文件），运行仿真 | 5 个检查点（`v(out)`，绝对时刻；τ = R·C = 1 ms，脉冲在 t = 1 ms 起跳、上升沿 1 µs）：0.5 ms = 0.000 V（容差 0.003）、2.003 ms = 3.165195 V、4.003 ms = 4.751686 V、6.003 ms = 4.966394 V、7.0 ms = 4.987600 V（后四点容差 0.01 V） | **通过**（D9-b 包；D14 Alpha 复现） | 源码 `29f3a426`（main，含 #34）、HAP `03B9616E…`。未修改的包内样例跑通：打开样例 → `Tools > Simulate` → 波形 → 用 `File > Save as to App Storage...` 取回同一次运行的 `result.raw`（53,379 字节、719 点）→ 按 `expected.json` 五点核对全部在容差内，最大偏差 0.000398 V（2.003 ms），与桌面基线一致；同次运行的 `input.net` 只有 `CC1/RR1/VV1`，日志无 `singular matrix`。**D14 在 Alpha 包 `C3F7C734…`（源码 `0a0df52c`，成员 C 的 D14 Alpha 构建基线）上重跑并复现同值**（719 点、最大偏差 0.000398 V），该包同时用于整流流程，满足「同一包跑两套」。[D9-b 波形](evidence/c-d9/d9-02-waveform.png) · [D9-b 网表](evidence/c-d9/d9-03-netlist.png) · [D9-b 日志](evidence/c-d9/d9-04-simulation-log.png) · [D9-b RAW 核对](evidence/c-d9/d9b-raw-check.log)（负例见 [d9b-raw-check-truncated.log](evidence/c-d9/d9b-raw-check-truncated.log)） · [D9-b 取回记录](evidence/c-d9/d9-files-listing.txt) · [D9-b 运行记录](evidence/c-d9/d9-rc-flow-run.log) · [D14 波形](evidence/c-d14/d14-03-rc-waveform.png) · [D14 RAW](evidence/c-d14/d14-rc.raw.gz) · [D14 核对输出](evidence/c-d14/d14-alpha-two-flows.log) · [D14 安装与运行](evidence/c-d14/d14-install-and-runtime.log) · [D9 记录](MEMBER_C_D9_RC_FLOW.md) · [D14 记录](MEMBER_C_D14_ALPHA_TWO_FLOWS.md) **D17 统一候选 HAP** `27BFA52E…` 复跑：导出 719 点，5/5 检查点通过，最大偏差 0.000398 V。[D17 记录](MEMBER_C_D17_FINAL_CANDIDATE_SAMPLES.md) |
| C4 | 整流样例打开 | 打开 `tests/files/samples/diode-rectifier/diode-rectifier.xsch` | 5 个元件与连线正确显示 | **通过**（D10 包） | 包内样例打开，`V1`（`Va = 10`、`freq = 50`）、`D1`、`R1 = 1k`、`C1 = 470u`、`Sim1`（`tstep = 10u`、`tstop = 60m`）与 `in`/`out` 标号、地符号均正确显示。[打开结果](evidence/c-d10/d10-01-diode-opened.png) · [D10 记录](MEMBER_C_D10_RECTIFIER_CORRUPT.md) §2 **D17 统一候选 HAP** 上打开正常，元件与连线显示完整；[D17 记录](MEMBER_C_D17_FINAL_CANDIDATE_SAMPLES.md) |
| C5 | 整流样例仿真 | 运行仿真 | 分两项：①三点电压检查（`v(out)`，容差 0.3 V）30 ms = 9.0645 V、40 ms = 8.8884 V、50 ms = 9.0645 V；②**纹波检查**——稳态完整周期 `t ∈ [40, 60] ms` 内 `max(v(out)) − min(v(out))`，纹波基准与容差待确认 | **部分通过**（D10 包；D14 Alpha 复现） | D10 在带包内 ngspice 的包上跑通：同一次运行的 `result.raw`（6008 点）三点电压 9.158440 / 8.965638 / 9.158440 V，偏差 0.093940 / 0.077238 / 0.093940 V，均在 0.3 V 容差内；纹波测得 **0.361087 V**（`[40,60] ms` 内 max 9.249499 V、min 8.888411 V），与样例说明的约 0.36 V 一致，但纹波基准与容差仍未确认，故整体记部分通过。**D14 在同一 Alpha 包 `C3F7C734…` 上重跑并复现同值**（6008 点、最大偏差 0.093940 V、纹波 0.361087 V），与 RC 流程同包。[D10 波形](evidence/c-d10/d10-03-waveform.png) · [D10 核对输出](evidence/c-d10/d10-check.log) · [D10 RAW](evidence/c-d10/d10-diode.raw.gz) · [D10 日志](evidence/c-d10/d10-simulation.log) · [D14 波形](evidence/c-d14/d14-06-diode-waveform.png) · [D14 RAW](evidence/c-d14/d14-diode.raw.gz) · [D14 核对输出](evidence/c-d14/d14-alpha-two-flows.log) · [D14 安装与运行](evidence/c-d14/d14-install-and-runtime.log) · [D10 记录](MEMBER_C_D10_RECTIFIER_CORRUPT.md) · [D14 记录](MEMBER_C_D14_ALPHA_TWO_FLOWS.md) **D17 统一候选 HAP** 复跑：导出 6,008 点，三点电压 3/3 通过，最大偏差 0.093940 V；纹波基准仍待确认。[D17 记录](MEMBER_C_D17_FINAL_CANDIDATE_SAMPLES.md) |
| C6 | 仿真失败后恢复 | 构造仿真失败（如移除库路径） | 有失败提示，仍可继续编辑与保存 | 待验 | 本轮无仿真后端，未执行；D7 仅回归文件链路。 |

## D. 平台与安装

| # | 用例 | 步骤 | 预期 | 状态 | 证据 |
|---|---|---|---|---|---|
| D1 | 干净安装 | 卸载后重新安装候选包 | 安装成功，可启动 | 部分通过 | 覆盖安装成功并可启动。**成员 C 的 D9-b 与 D10 环境记录均注明先执行 `bm uninstall` 再执行 `hdc install -r`**（历史调试包上的干净安装）；**候选包上的干净安装与启动仍待 D15 复测**。[D9-b 记录](MEMBER_C_D9_RC_FLOW.md) §1 · [D10 记录](MEMBER_C_D10_RECTIFIER_CORRUPT.md) §1 **D15 状态更新**：统一候选 HAP 的 D1 仍为**待复测**（组长候选 HAP 尚未提供）。成员 C 在**自建包** `60349798…`（源码 `c1f8217c`）上完成干净安装与启动，单独记录为通过，见下一行 D1（自建包）。[D15 记录](MEMBER_C_D15_CLEAN_INSTALL.md) §2 |
| D1（自建包） | 干净安装（成员 C 自建包） | 卸载后重新安装自建包 `60349798…` | 安装成功，可启动 | **通过**（限自建包） | **本行只覆盖成员 C 自建包，不等同于统一候选 HAP 的 D1。** `bm uninstall` 后核对 `bm dump -a` 计数为 **0**、`/data/app/el2/100/base/com.caneda.desktop` 与 `/data/app/el1/bundle/public/com.caneda.desktop` 均已移除；重新安装成功（`updateTime=1796692163556`，复测 `1796693267294`），启动后元件树显示 Active/CMOS/Measurement/Miscellaneous 分组，`Help > Example circuits...` 列出两套样例且未回退网页——D8 记录的「覆盖安装保留旧 `QSettings` 致元件空框、示例回退网页」在干净安装下不复现。[启动](evidence/c-d15/d15-01-clean-install-launch.png) · [示例对话框 diode-rectifier](evidence/c-d15/d15-02-examples-listed.png) · [示例对话框 rc-lowpass](evidence/c-d15/d15-03-example-picker-rc.png) · [运行记录](evidence/c-d15/d15-clean-install-run.log) |
| D2 | 安装后首次启动 | 首次启动应用 | 窗口正常，无崩溃 | **通过**（D3 包） | 主窗口、菜单栏、元件面板与画布正常；首版因缺 `libQt5OpenGL.so` 启动即崩，补齐后稳定。证据来自 **D3 包**（`d5970a8b`）；D4 包沿用同一 `libcaneda.so` 与库集合，但未单独留启动截图。[01-launch](evidence/c-d3/01-launch.jpeg) |
| D3 | 文件选择回调 | 通过平台桥接选择样例文件 | 能拿到路径并打开 | **通过**（D3 包 + D5 最终包） | D3 包：系统选择器选中文件可打开，`io.qt.appArgsJson` 启动参数亦能把路径传入 `main()`（[07-open-dialog-saved-file](evidence/c-d3/07-open-dialog-saved-file.jpeg)）。D5 最终包 `e18dea27…`：`File > Open...` 仍走系统选择器，成功打开共享目录中的外部工程 `rc-lowpass-d5.xsch`（[系统选择器](evidence/c-d5/d5-p1-open-system-picker.jpeg) · [打开结果](evidence/c-d5/d5-p1-external-opened.jpeg)） |
| D4 | 文件选择取消 | 在系统文件对话框中取消 | 应用收到取消状态，不崩溃 | **通过** | 系统打开对话框取消后返回原文档，标签页与画布内容保持，应用不崩溃。[取消后](evidence/c-d4/d4-cancel-open.jpeg) · [D4 记录](MEMBER_C_D4_WRITE_CANCEL_CORRUPT.md) |
| D5 | 沙箱路径 | 在应用可写目录读写样例 | 读写均成功 | **通过** | 最终 HAP `e18dea27…` 用 `File > Save as to App Storage...` 在私有目录 `/data/app/el2/100/base/com.caneda.desktop/files` 写出**新副本** `rc-lowpass-d5.xsch`（修改时间 2026-11-28 14:20，3575 字节，SHA-256 `c1f46aebd0f8168d2f87a1f44e309d0b994973654ec3ae7a93f35a8d52afeaaf`）；结束进程并重启（PID 2885→7213）后，用 `File > Open from App Storage...` 打开该副本，内容完整。D7 在同一 HAP 上再次另存 `rc-lowpass-d7-save.xsch`，退出前 PID 20756、重启后 PID 5313，重开后大小仍为 3575 字节、SHA-256 仍为 `c1f46aeb…`。同一 HAP 上系统选择器入口仍可用（见 A5 与 D5 记录 §4.2）。[D5 文件检查](evidence/c-d5/d5-p2-file-check.log) · [D7 另存成功](evidence/c-d7/d7-03-saved-copy.png) · [D7 重开结果](evidence/c-d7/d7-10-reopened-saved-copy.png) · [D7 文件记录](evidence/c-d7/d7-save-after.log) · [D5 记录](MEMBER_C_D5_SAMPLES_ACCEPTANCE.md) |
| D6 | 示例工程与资源路径 | `Help > Example circuits...` 应列出并打开包内样例；元件库、图标与示例三条路径可解析 | 两套样例均列出且可打开，元件以符号渲染 | **通过** | 干净安装（`bm uninstall` + 安装，`updateTime=1796114804190`，HAP `646FA3FB…`）后该入口列出 `diode-rectifier/diode-rectifier.xsch`、`rc-lowpass/rc-lowpass.xsch`。RC 样例：符号与属性完整渲染；二极管整流样例：同一修正包内从 `Help > Example circuits...` 选中并打开，`V1`（`Va = 10`、`freq = 50`）、`D1`、`R1 = 1k`、`C1 = 470u`、`Sim1`（`tstep = 10u`、`tstop = 60m`）均以符号渲染；元件面板显示 Active/CMOS 等分组。此前该入口只打开外部网页。另用只删掉 `samples/` 的变体包验证兜底分支：枚举为空时拉起 `github.com/Caneda/Examples`，应用保持响应。覆盖安装保留旧 `QSettings` 库路径导致的空符号已确认原因（§4.1）；同一会话中示例回退网页的原因**待确认**（§4.2），不计入本行通过依据。[对话框](evidence/c-d8/d8-01-examples-dialog.png) · [下拉列表](evidence/c-d8/d8-02-examples-list.png) · [RC 打开结果](evidence/c-d8/d8-03-example-opened.png) · [整流样例选中](evidence/c-d8/d8-06-examples-diode-selected.png) · [整流打开结果](evidence/c-d8/d8-07-diode-opened.png) · [整流符号放大](evidence/c-d8/d8-08-diode-symbols.png) · [无 samples 回退](evidence/c-d8/d8-09-no-samples-url-fallback.png) · [回退后仍响应](evidence/c-d8/d8-10-no-samples-responsive.png) · [首轮日志](evidence/c-d8/d8-examples-run.log) · [复核日志](evidence/c-d8/d8-fix-round2-run.log) · [D8 记录](MEMBER_C_D8_EXAMPLES_RESOURCES.md) |

### D5 辅助观察

| 编号 | 观察项 | 结果 | 证据 |
|---|---|---|---|
| D5-O1 | 包内 `resfile` 读取 | 通过。元件库与 RC 样例均从 `/data/storage/el1/bundle/entry/resources/resfile/caneda/` 加载。 | [01-launch](evidence/c-d3/01-launch.jpeg) · [02-open-rc-sample](evidence/c-d3/02-open-rc-sample.jpeg) |
| D5-O2 | 系统文件选择器保存 | 通过。通过系统选择器将当前文档另存为副本，保存后标题与标签页更新。 | [04-save-as-dialog](evidence/c-d3/04-save-as-dialog.jpeg) · [05-after-save](evidence/c-d3/05-after-save.jpeg) |

D5 的最终通过依据是上表中的应用私有 `files` 目录保存与重开闭环；上述两项保留为包内资源读取和系统选择器路径的辅助证据。

## 桌面基线（D1、D5）

无 GUI 环境下的样例回归，用于确认样例本身仍有效。D5 于 2026-11-28 重新执行并归档结果：

| 项目 | 结果 | 证据 |
|---|---|---|
| RC 样例网表生成 | 通过，719 点 | `verify_samples.py` |
| RC 数值对照 | 通过，最大偏差 0.000398 V（容差 0.01 V） | 闭式解对照 |
| 整流样例网表生成 | 通过，6008 点 | `verify_samples.py` |
| 整流数值对照 | 通过，最大偏差 0.094 V（容差 0.3 V） | ngspice-47 |
| 几何连通性 | 通过，无悬空线端 | 连线端点检查 |

桌面基线不等于 HAP 验收。上表只能说明样例文件本身正确、Python 生成的网表通过数值对照。

预期值来源与独立性分级见 [D6 记录](MEMBER_C_D6_SAMPLE_EXPECTATIONS.md)：RC 的期望值来自有限上升沿闭式解，可由 `tests/simulation/check_rc.py` 独立复算并有成员 B 三份 RAW 交叉验证；整流的期望值目前只有 ngspice-47 单一来源，属同源验证，独立来源待补。引用数值时需注明采样方式——本表用最近采样点，B 的固定网表对照用线性插值，两者误差不同。

以下各项未由桌面基线覆盖，仍按 A–D 组用例在模拟器上待验：

- Caneda 自己打开工程文件并正确显示元件与连线（C1、C4）。
- Caneda 自己从原理图导出网表（C3、C5），而不是由 `verify_samples.py` 生成。
- Caneda 自己调用 ngspice 运行仿真并显示波形（C3、C5）。
- 界面操作、保存后重开与退出重启（A 组、C2）。

## 模拟器环境预检（2026-11-24）

本机 DevEco Studio 已可启动 MateBook Pro 模拟器，用于确认后续验收的环境前提。以下结果只覆盖设备与文件系统层，**不含 Caneda 应用本身**。

| 项目 | 结果 | 证据 |
|---|---|---|
| 模拟器启动 | 通过 | Emulator 26.0.0.400，`hdc list targets` 返回 `127.0.0.1:5555` |
| 设备类型 / ABI | 2in1，x86_64 | `const.product.devicetype`、`const.product.cpu.abilist` |
| 系统版本 / API | HarmonyOS 7.0.0.107，API 26 | `const.product.software.version` |
| 沙箱写读 | 通过 | `/data/local/tmp` 建目录、写 13 字节、读回一致 |
| 只读路径保护 | 通过 | 写 `/system` 返回 Read-only file system |
| 样例文件下发 | 通过 | 两套样例经 `hdc file send` 传至模拟器，MD5 与本地一致 |
| 样例回传解析 | 通过 | 回传的 `rc-lowpass.xsch` 仍解析为 4 元件、8 连线、3 端口 |

### D4 后仍未覆盖（截至 D13 的最新状态）

D4 完成了 A4、A6、A7、A8、B1–B7 与 D4 的模拟器实测。此后 D8–D11 又补了示例入口、完整 RC 流程、整流样例与损坏文件复测、保存失败与取消提示。以下项目**至今仍未覆盖**：

- A1、A3：新建并保存、修改属性后覆盖保存（A3 受模拟器输入法授权页阻断）。
- 用户自定义文件名保存；保存对话框的文件名预填为后缀，输入法授权页阻断文本注入。
- 保存中断后的文件完整性，以及系统选择器目标目录的字节级/残留文件校验（媒体目录对 shell 不可读）。
- C2（RC 样例编辑）、C6（仿真失败后恢复）。
- C5 的纹波判定：基准与容差待确认。
- A8 的写入/关闭失败分支；A8 重复空错误框（C-D4-01）已于 D16 修复并通过设备复测；B6 缺库提示与保存数据丢失（C-D4-02）已于 D17 修复并通过设备复测。
- D1 的干净安装（需先卸载），计划 D15 候选包阶段执行。

已由后续轮次覆盖、不再列入：D6 示例入口与资源路径（D8）、C3 完整 RC 流程（D9-b）、C4 整流样例打开与 C5 三点电压（D10）、B7 实际网表生成与悬空节点跳过（D10）、A7 应用存储对话框的目录级残留核验（D11）。

全量状态与阻塞原因汇总见 [D13 记录](MEMBER_C_D13_SIMULATOR_SUMMARY.md)。

## 缺陷清单

| # | 日期 | 用例 | 现象 | 严重度 | 负责人 | 状态 |
|---|---|---|---|---|---|---|
| C-D4-01 | 2026-11-27 | A8 | 保存失败首个提示关闭后，再次弹出标题为文件路径、正文为空的错误框；`FormatXmlSchematic::save()` 失败时未回填 `errorMessage` | 中 | 成员 C（组长协助） | **已修复（D16 设备复测通过）** |
| C-D4-02 | 2026-11-27 | B6 | 缺失库元件仅写日志并被跳过，界面无缺库提示；保存时会丢失该元件的名称、库、标签和参数 | 中 | 成员 C（成员 A 协助） | **已修复（D17 设备复测通过）** |

静态审查另有 5 项待复核发现（R1–R5），见 `docs/MEMBER_C_D2_WRITE_REOPEN.md` §4。均未在 HAP 内复现，确认后再进入本表。

## 待补验项（截至 D13）

按阻塞类型分组；逐条状态与证据见 [D13 记录](MEMBER_C_D13_SIMULATOR_SUMMARY.md)。

**环境阻塞（模拟器/沙箱限制）**

- A1 新建并保存、A3 修改属性后覆盖保存：D7 尝试属性编辑但未命中 R 值单元格；属性值输入受模拟器输入法授权页阻断，见 `docs/MEMBER_C_D3_SAVE_REOPEN.md` §4。 **D15 补充**：属性值输入**可绕过**——`uinput -K -t` 文本注入无效，但逐键注入（`KEY_BACKSPACE`×2 → `KEY_2` → `KEY_K` → `KEY_ENTER`）可把 R1 由 `1k` 改为 `2k`（**本次观察、待补证**；现有 `d15-04` 为改值前 `R = 1k` 画面），**D13 的「输入法阻断」结论需修订**。本轮仍未完成 A1/A3，原因是「另存到应用存储」对话框的确认路径不可触发（点击 Save、Enter、Tab+Space、鼠标按下抬起均无响应，ESC 与字段键码输入正常；**本次观察、待补证**，现有 `d15-09` 为仿真完成横幅，未拍到该对话框）。
- C2 RC 样例编辑：D7 未形成「改值 → 保存 → 重开」闭环。**组长已在 D9 统一 Alpha 包（`BCF77B08…`）上完成同内容验证**（R1 改 2 kΩ、另存到应用存储、退出重启后重开，宿主读回 `R=2000`，SHA-256 `A15D367D…`）；成员 C 的待验项保留，最新候选 HAP 上需复跑。 **D15 补充**：属性修改操作有逐键注入的文字记录（本次观察、待补证）；系统另存与重开只有文字记录——现有 `d15-10` 仅 File 菜单、`d15-11` 画布仍为 `R = 1k`，**不能支撑读到 `R = 2k`**，因此 **D15 自建包的 C2 记为待补证**。**应用存储另存路径**仍受阻（同上）。成员 C 的待验项保留，最新候选 HAP 上需复跑。
- 用户自定义文件名保存：保存对话框的文件名预填为后缀，文本注入被输入法授权页拦截。
- 系统文件选择器目标目录的残留核验：共享媒体目录 `/storage/media/100/local/files` 对 shell 不可读；A7 已改用应用存储对话框完成目录级核验（D11），媒体目录这一路径仍未核验。
- 保存后文件的字节级校验：应用存储另存的文件可取回并校验 SHA-256（D5/D7/D11），经系统选择器落盘的文件不可读。
- 非 ASCII 标签的保存与重开：保存编码依赖系统 locale，见 D2 记录 R4。

**需修复后复测**

- A8 重复空错误框（C-D4-01）。
- ~~B6 缺库无界面提示（C-D4-02）。~~ 已于 D17 修复并通过设备复测，见 [D17 B6 记录](MEMBER_C_D17_B6_MISSING_LIBRARY.md)。

**未执行**

- A8 的写入/关闭失败分支：打开成功后 `stream << text` 或 `file.close()` 失败时的提示、撤销栈与文档状态、原文件完整性（承接 D2-8）；需磁盘满或目标被替换，模拟器内无法安全构造。
- 保存中断后的文件完整性。
- C6 仿真失败后恢复。
- D1 候选包干净安装与启动，计划 D15 候选包阶段。成员 C 的 D9-b、D10 历史调试包上已做过 `bm uninstall` + `hdc install -r`，本项只保留候选包上的复测。

**待组长确认**

- C5 整流纹波的基准与容差：实测 `t ∈ [40, 60] ms` 峰峰值 0.361087 V，与样例说明的约 0.36 V 一致，但判定基准未确认。

**本期不覆盖**

- PC 窗口恢复三项已由组长在 D10 的 PC 模拟器上确认（最小化后恢复、最大化后还原、退出重启后布局恢复），见 [LEADER_D10_WINDOW_RELEASE.md](LEADER_D10_WINDOW_RELEASE.md)；**完整窗口尺寸与键鼠专项由成员 A 负责**，候选包复测项按实际证据列出。
- 真机行为本期不覆盖。
- 平板分发与验证（包体声明含 `tablet`，AGC 首发登记为 PC/2in1，见 D12 记录）。

已由 D8–D11 覆盖、不再列入本表：D6 示例入口与资源路径、C3 完整 RC 流程、C4 整流样例打开、C5 三点电压、B7 实际网表生成与悬空节点跳过、A7 应用存储对话框的目录级残留核验。
