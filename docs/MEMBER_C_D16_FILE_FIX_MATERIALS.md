# 成员 C · D16 文件阻断修复与材料初稿提交

- 日期：2026-12-09
- 分支：`fix/c-d16-file-blockers`
- 计划项：D16「修复文件阻断问题并提交材料初稿」
- 结论：**C-D4-01（保存失败重复弹空框）修复已通过设备复测**（单个可读提示、失败后可编辑与另存）；A8 仍为部分通过（写入/关闭失败分支未构造）；商店文案与开源清单初稿已随本 PR 提交组长复核。

## 1. 本轮文件阻断范围

按 [D14 功能冻结与缺陷分工](LEADER_D14_FEATURE_FREEZE.md)，成员 C 主责的文件类缺陷为 **C-D4-01（A8）保存失败重复弹空框**。本轮只改这一项代码，不改变 A1/A3/C2 的环境/输入结论：

| 项目 | 本轮处理 |
|---|---|
| C-D4-01 保存失败重复弹空框 | **已修复并通过设备复测**，见 §2 |
| A1 / A3 应用存储另存确认路径不可触发 | 环境/输入问题，未改代码；D15 记录为「本次观察、待补证」 |
| C2 系统另存后重开读到 2k | 证据待补，未改代码；D15 记录为「待补证」 |
| C-D4-02 缺库仅写日志 | 属元件库提示，不在「文件阻断」范围；仍待修复（成员 C 主责、成员 A 协助） |

## 2. C-D4-01 根因与修复

### 2.1 根因

`FormatXmlSchematic::save()` 与 `FormatXmlSymbol::save()` 在 `QFile::open()` 失败时：

1. 直接弹出 `QMessageBox::critical(nullptr, "Error", "Cannot save document!")`；
2. 返回 `false`，但**没有回填** `IDocument::save(QString *errorMessage)` 的错误信息。

调用方（`MainWindow::save()`、`SaveDocumentsDialog`）收到 `false` 后再弹第二个对话框；由于 `errorMessage` 为空，第二个框只有文件路径标题、正文为空。这就是 A8 观察到的「先 `Cannot save document!`，再空正文重复框」。

### 2.2 修改

| 文件 | 修改 |
|---|---|
| `src/fileformats.h` | `FormatXmlSchematic::save` / `FormatXmlSymbol::save` 增加 `QString *errorMessage = nullptr` |
| `src/fileformats.cpp` | 删除两个 `save()` 内部的 `QMessageBox`；失败时回填 `QFile::errorString()`（无场景时回填对应说明） |
| `src/idocument.cpp` | `SchematicDocument::save()`、`SymbolDocument::save()` 把 `errorMessage` 传给格式层 |
| `src/mainwindow.cpp` | `saveAsTo()` 用 `selectedFiles().value(0)` 替代 `.first()`，避免对话框接受但无选中文件时越界 |

修复后**单文件保存**路径（`MainWindow::save()`）只由调用方弹一次提示，正文为可读的 `Cannot save document: <系统错误>`；保存失败时 `SchematicDocument::save()` 在清除撤销栈之前返回，文档仍保持已修改状态，可继续编辑或另存。

**批量保存路径**（`SaveDocumentsDialog`）的汇总提示仍为 `Could not save some files`；本次格式层改动移除了原先文件打开失败时的额外 `Cannot save document!` 弹框，因此批量失败时不会再叠加格式层弹框，但汇总提示本身未改。批量路径未单独复测。

### 2.3 验收判据对照

D14 冻结文档对 C-D4-01 的验收要求是「只弹一次可读错误提示，编辑和另存可继续」：

| 判据 | 代码路径 | 设备复测（D16） |
|---|---|---|
| 单文件只弹一次提示 | `MainWindow::save()` 调用方弹一次，格式层不弹 | **通过**：只出现 1 个错误框（`d16-02`） |
| 单文件提示可读 | 正文回填 `QFile::errorString()` | **通过**：正文 `Cannot save document: Permission denied`（`d16-02`） |
| 关闭后无重复 | 格式层不再弹第二个框 | **通过**：关闭后无空正文重复框（`d16-03`） |
| 编辑可继续 | 失败时不清撤销栈、不改文档修改标记 | **通过**：关闭提示后拖动 R1，标题出现 `*`（`d16-03`） |
| 可另存 | 失败后文档状态保留，可再走 `File > Save as to App Storage...` | **通过（同一轮）**：应用自身 Qt `Save File` 对话框（bundle `com.caneda.desktop`）保存，标题失去 `*`；文件 3,574 字节，SHA-256 `f9c4f36c…`（`d16-07`/`d16-08`/`d16-09`） |
| 批量保存提示 | `SaveDocumentsDialog` 汇总提示仍为 `Could not save some files`；格式层额外弹框已移除 | **未单独复测**；不纳入本次「具体系统错误」结论 |

## 3. 验证

- **桌面 CI 构建**：`desktop-and-stage` **通过**（1m26s，[run 48216939625](https://github.com/xiaotaop/caneda-harmonyos/actions/runs/48216939625)），编译了 `fileformats`、`idocument` 与 `mainwindow` 的全部改动。
- **设备复测（2026-12-09，同一轮）**：在 `127.0.0.1:15557`（HarmonyOS 7.0.0.107 / API 26 / x86_64 / 2in1）安装 D16 HAP（41,484,548 字节，SHA-256 `3A2F84BC42ACE489DE891083746448D7DEAC5C853B8B48DCB4FE3DD85E49C2E7`），打开包内 RC 样例触发只读保存失败。结果：单个可读错误框、关闭后无重复空框、失败后拖动 R1（标题出现 `*`）、通过 `File > Save as to App Storage...` 的应用自身 `Save File` 对话框另存并失去 `*`；文件落盘 `/data/app/el2/100/base/com.caneda.desktop/files/rc-lowpass.xsch`，3,574 字节，SHA-256 `f9c4f36c…`（与未编辑副本 `c1f46aeb…` 不同，说明编辑已落盘）。完整命令与证据见 [复测记录](evidence/c-d16/d16-a8-retest.log)。
- **静态核对**：`FormatXmlSchematic::save` / `FormatXmlSymbol::save` 已无内部 `QMessageBox`；`SchematicDocument::save` / `SymbolDocument::save` 均传递 `errorMessage`。

## 4. 材料初稿提交

本轮把 D12 起草的两份材料作为 D16 初稿提交组长复核，内容未做未经确认的改动：

| 材料 | 内容 | 本轮状态 |
|---|---|---|
| [商店文案初稿](STORE_LISTING_DRAFT.md) | 应用信息、描述、已验证卖点、权限说明、已知限制、截图候选 | 提交复核 |
| [第三方开源组件与许可证清单](OPEN_SOURCE_NOTICES.md) | 随包二进制、版本、许可证、随包许可文本与缺口 | 提交复核 |

需要在 D17/D18 前由组长确认或继续补齐的事项：

- 发布主体、正式版本号与分发地区（AGC 控制台）；
- 模板默认权限是否裁剪（相机、麦克风、位置、蓝牙等）；
- Qt 采用 LGPLv3 还是商业许可，以及 Qt/Qwt/libc++ 许可证全文入包；
- 正式商店截图的裁剪/重拍；
- 正式签名包出包后重新解包核对开源清单。

## 5. 未完成与边界

- **C-D4-01 已修复并通过设备复测**：D14 冻结文档的四项判据均已满足，见 §2.3 与 [复测记录](evidence/c-d16/d16-a8-retest.log)。
- **A8 仍为部分通过**：C-D4-01 重复弹框已解决，但 A8 的「写入/关闭失败分支」（磁盘满、目标被替换）仍未构造。
- **C-D4-02 未修复**：缺库符号仅写日志，属另一项缺陷，需在后续轮次处理。
- **A1 / A3 / C2**：仍受应用存储另存确认路径与证据缺口影响，本轮未改代码。
- 本 PR 不包含正式签名包、AGC 提交或材料终审。

## 6. 相关文件

| 文件 | 用途 |
|---|---|
| `src/fileformats.h` / `src/fileformats.cpp` | 格式层保存错误回填，移除内部弹框 |
| `src/idocument.cpp` | 文档保存传递 `errorMessage` |
| `src/mainwindow.cpp` | 另存对话框空选择保护 |
| `docs/MEMBER_C_ACCEPTANCE.md` | A8 与 C-D4-01 状态更新 |
| `docs/STORE_LISTING_DRAFT.md` | 商店文案初稿 |
| `docs/OPEN_SOURCE_NOTICES.md` | 开源清单初稿 |
| `docs/evidence/c-d16/d16-a8-retest.log` | A8 / C-D4-01 设备复测命令与结果 |
| `docs/evidence/c-d16/d16-01` … `d16-03` | RC 打开、单个错误框、关闭后无重复并显示编辑 `*` |
| `docs/evidence/c-d16/d16-07` / `d16-08` | 应用存储 `Save File` 对话框与另存完成 |
| `docs/evidence/c-d16/d16-09-appstorage-file-check.log` | 同一轮文件落盘核验（3574 字节，SHA-256 `f9c4f36c…`） |
