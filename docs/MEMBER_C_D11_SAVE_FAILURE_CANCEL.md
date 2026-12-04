# 成员 C · D11 保存失败与取消提示

- 日期：2026-12-04
- 分支：`feature/c-d11-save-failure-cancel`
- 计划项：D11「验证保存失败和取消提示」
- 结论：**A6 通过、A7 通过（应用存储另存取消，目录核验无残留）、A8 仍为部分通过**——重复空错误框（C-D4-01）在当前包上复现，写入/关闭失败分支仍未构造出来。

## 1. 环境与产物

| 项目 | 值 |
|---|---|
| 设备 | DevEco Studio 模拟器 `127.0.0.1:5557`，HarmonyOS 7.0.0.107 / API 26 / x86_64 / 2in1 |
| 被测 HAP | D10 包 `A2431C30…`（41,483,746 字节，源码 `29f3a426`，`updateTime=1796259914494`），与 D10 记录同一包 |
| 打开方式 | `aa start --ps io.qt.appArgsJson` 指向包内 `resfile/share/caneda/samples/rc-lowpass/rc-lowpass.xsch`（只读路径） |
| 进程 | PID 19988（全部用例期间未重启） |

包内 `resfile` 只读，正好用于 A6/A8 的保存失败路径；应用私有目录 `…/files` 对 shell 可读（0777），本轮用它做 A7 的目录级残留核验。

## 2. A6 · 只读路径保存失败

| 步骤 | 结果 | 证据 |
|---|---|---|
| 打开包内 RC 样例后执行 `File > Save` | 弹出 `Error / Cannot save document!`（`FormatXmlSchematic::save` 里 `QFile::open(WriteOnly)` 失败，`src/fileformats.cpp:78-83`） | [保存失败提示](evidence/c-d11/d11-a6-readonly-error.png) |
| 关闭提示 | 进程 PID 19988 仍存活，画布与标签页保持原样 | 同上 |

## 3. A7 · 取消另存

| 步骤 | 结果 | 证据 |
|---|---|---|
| 记录私有目录列表（取消前） | `input.net`、`result.raw`、`simulation.log`、`simulations/`（D10 遗留产物） | [列表对比](evidence/c-d11/d11-a7-listing-diff.log) |
| `File > Save as to App Storage...` | 对话框根目录 `…/files`，文件名预填 `rc-lowpass.xsch` | [另存对话框](evidence/c-d11/d11-a7-saveas-dialog.png) |
| 点 `Cancel` | 标题仍为 `rc-lowpass.xsch`（无 `*`），标签页与画布内容不变 | [取消后](evidence/c-d11/d11-a7-after-cancel.png) |
| 再次记录私有目录列表（取消后） | 与取消前**逐行相同**（`diff` 无输出），没有残留空文件或临时文件 | [列表对比](evidence/c-d11/d11-a7-listing-diff.log) |

结论：应用存储另存对话框取消后"文档保持未修改、无残留文件"两项都通过。边界：系统文件选择器（共享媒体目录）取消的残留仍无法做目录级核验——该目录对 shell 不可读，D4 只验证了界面不变与不崩溃，这条限制保持不变。

## 4. A8 · 保存失败提示（缺陷仍存在）

| 步骤 | 结果 | 证据 |
|---|---|---|
| 关闭 A6 的 `Cannot save document!` | 立刻再弹出第二个错误框：标题是文件路径 `/data/storage/el1/bundle/entry/resources/resfile/...`，正文为空，只有一个 `OK` | [重复空错误框](evidence/c-d11/d11-a8-duplicate-empty.png) |
| 关闭第二个对话框后继续操作（**未做编辑**） | 应用正常响应；直接执行 `File > Save as to App Storage...` 成功写出 `rc-lowpass.xsch`（3575 字节，SHA-256 `c1f46aeb…`，与 D5/D7 另存副本一致），进程未重启。由此只能确认「可继续操作并另存」；**编辑恢复未单独验证**（本轮未在保存失败后修改元件参数） | [失败后另存成功](evidence/c-d11/d11-a8-save-after-failure.png) · [归档副本](evidence/c-d11/d11-saved-rc-lowpass.xsch) |

根因与 D4 记录一致：`FormatXmlSchematic::save()` 在 `QFile::open` 失败时已经弹了 `Cannot save document!`，但没有回填 `errorMessage`，外层 `MainWindow::save()` 仍按失败再弹一次 `"%1 : File save error"`，于是出现标题为路径、正文为空的重复框（C-D4-01，未修）。

**未覆盖**：写入/关闭失败分支（`stream << text` 或 `file.close()` 失败）需要磁盘满或目标被替换等条件，本轮仍无法在模拟器里安全构造；判据（提示可读、撤销栈不清空、文档仍标为已修改、原文件不被截断）保持不变，承接 D2-8。

## 5. 结论边界

- A6 通过：只读路径保存失败提示可读，应用不崩溃。
- A7 通过（应用存储对话框）：文档未修改、目录无残留；系统选择器的媒体目录残留仍不可核验。
- A8 部分通过：可继续操作并另存已验证，**编辑恢复未单独验证**；重复空错误框仍在（C-D4-01），写入/关闭失败分支未验证。
- 被测包仍是 C 自建的 D10 调试包，不是组长 D9 的统一 Alpha 包；Alpha 包到位后需复跑 A6/A7 与 A8 的打开失败分支。

## 6. 本次归档

| 文件 | 用途 |
|---|---|
| `docs/MEMBER_C_D11_SAVE_FAILURE_CANCEL.md` | 本记录 |
| `docs/evidence/c-d11/d11-a6-readonly-error.png` | 只读路径保存失败提示 |
| `docs/evidence/c-d11/d11-a8-duplicate-empty.png` | 路径开头的空正文重复错误框 |
| `docs/evidence/c-d11/d11-a7-saveas-dialog.png` | 应用存储另存对话框 |
| `docs/evidence/c-d11/d11-a7-after-cancel.png` | 取消后文档状态 |
| `docs/evidence/c-d11/d11-a7-listing-diff.log` | 取消前后目录列表与 diff |
| `docs/evidence/c-d11/d11-a8-save-after-failure.png` | 失败后另存成功 |
| `docs/evidence/c-d11/d11-saved-rc-lowpass.xsch` | 失败后另存出的文件（3575 字节） |
