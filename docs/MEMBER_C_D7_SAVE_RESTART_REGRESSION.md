# 成员 C · D7 保存、退出、重启与打开回归

- 日期：2026-11-30
- 分支：`feature/c-d7-save-restart-regression`
- 计划项：D7「回归保存、退出、重启和打开」
- 被测包：D5 final HAP `com.caneda.desktop` 1.0.0，SHA-256 `e18dea274b17489dc0331236aa8a1befe5751af9cc3c837c8169e68f9c49a756`
- 本轮设备：DevEco Studio 模拟器 `127.0.0.1:5555`，HarmonyOS 7.0.0.107 / API 26 / x86_64 / 2in1
- 结论：**Save as to App Storage 另存新副本 → 退出 → 重启 → 从应用存储重新打开**闭环通过；新副本在退出前与重开后 SHA-256 不变，内容完整。A3（覆盖保存）与 C2（样例编辑）仍未形成有效属性修改闭环，保持 `待验`。候选 HAP `1c189d52…` 本轮未找到，未安装、未测试。

## 1. 环境与基线

| 项目 | 值 | 证据 |
|---|---|---|
| 已安装 HAP | `com.caneda.desktop` 1.0.0，`e18dea27…`，32,047,426 字节，`installTime=1795666416313`，`updateTime=1795846406226` | [d7-hap-check.log](evidence/c-d7/d7-hap-check.log) |
| 另存前源文档 | `rc-lowpass-d7.xsch` 已打开，标题带 `*`；本次不覆盖该源文件，而是另存新副本 | [另存前状态](evidence/c-d7/d7-00-source-opened.png) |
| 新副本（退出前） | `rc-lowpass-d7-save.xsch`，路径 `/data/app/el2/100/base/com.caneda.desktop/files/rc-lowpass-d7-save.xsch`，3575 字节，mtime `2026-11-30 14:47`，SHA-256 `c1f46aebd0f8168d2f87a1f44e309d0b994973654ec3ae7a93f35a8d52afeaaf` | [d7-save-before.log](evidence/c-d7/d7-save-before.log) |
| 候选 HAP `1c189d52…` | 计划中提到的 `official-build/.../entry-default-unsigned.hap` 未在 `D:\`、`D:\dsh_project`、桌面、下载、文档下找到；本轮未安装、未测试 | [d7-hap-check.log](evidence/c-d7/d7-hap-check.log) |

D7 以已安装的 D5 final HAP 为唯一实测基线。计划中的 `1c189d52…` 包来源未确认且当前机器上不存在，不能作为 D7 结论依据，也不能登记为 Alpha 基线。

## 2. Save as to App Storage 保存回归（通过）

| 步骤 | 操作 | 结果 | 证据 |
|---|---|---|---|
| S0 | 打开源文档并进入 `File` 菜单 | `Open from App Storage...`、`Save`、`Save as to App Storage...`、`Quit` 均可见 | [另存前状态](evidence/c-d7/d7-00-source-opened.png) · [File 菜单](evidence/c-d7/d7-01-file-menu.png) |
| S1 | 执行 `File > Save as to App Storage...`，将文件名设为 `rc-lowpass-d7-save.xsch` | 保存对话框定位到应用私有 `files` 目录，文件名完整显示 | [另存对话框](evidence/c-d7/d7-02-saveas-dialog.png) |
| S2 | 点击 `Save` 完成新副本写出 | 新副本出现在私有目录；退出前为 3575 字节，SHA-256 `c1f46aeb…` | [另存成功](evidence/c-d7/d7-03-saved-copy.png) · [d7-save-before.log](evidence/c-d7/d7-save-before.log) |
| S3 | 在另存后拖动 R1，制造未保存修改 | 当前标签页标题出现 `*`；未执行覆盖保存，目标仍是内存中的未保存状态 | [未保存修改](evidence/c-d7/d7-04-modified-before-quit.png) |
| S4 | 执行 `File > Quit`，在 `Save Documents` 提示中选择 `Do not Save` | 进程 PID 20756 退出，`pidof com.caneda.desktop` 无输出；新副本未被改写 | [退出提示](evidence/c-d7/d7-05-quit-save-prompt.png) · [退出后](evidence/c-d7/d7-06-after-quit.png) |
| S5 | 执行 `aa start -a QAbility -b com.caneda.desktop` 重启 | 新进程 PID 5313，应用主窗口正常启动 | [重启后](evidence/c-d7/d7-07-restarted.png) · [d7-save-after.log](evidence/c-d7/d7-save-after.log) |
| S6 | 执行 `File > Open from App Storage...` 并选中 `rc-lowpass-d7-save.xsch` | 对话框正确列出并选中保存副本 | [应用存储对话框](evidence/c-d7/d7-08-open-from-app-storage.png) · [选中副本](evidence/c-d7/d7-09-saved-copy-selected.png) |
| S7 | 打开并复核新副本 | 标题为 `rc-lowpass-d7-save.xsch`，无 `*`；内容完整，文件 SHA-256 仍为 `c1f46aeb…` | [重开结果](evidence/c-d7/d7-10-reopened-saved-copy.png) · [d7-save-after.log](evidence/c-d7/d7-save-after.log) |

**判定**：D7 的「另存新副本 → 退出 → 重启 → 打开」闭环通过。重开后可见 `R = 1k`、`C = 1u`、`PW = 20m`、`V1 = 0`、`V2 = 5`、`per = 40m`、`Sim1 tstep=10u / tstop=7m`；新副本退出前后均为 3575 字节，SHA-256 均为 `c1f46aebd0f8168d2f87a1f44e309d0b994973654ec3ae7a93f35a8d52afeaaf`。

> 边界：这里的通过证据是“另存为新副本后，重启仍可打开且字节不变”，不等于对原文件执行覆盖保存。A3 的覆盖保存与 C2 的属性编辑仍为 `待验`。

## 3. A3 / C2 属性编辑尝试（未通过）

| 尝试 | 操作 | 结果 | 证据 |
|---|---|---|---|
| 属性对话框 | 打开 R1 属性对话框，表格显示 `R = 1k` | 入口可用，但未完成有效修改 | [d7-ui-attempt.log](evidence/c-d7/d7-ui-attempt.log) |
| 输入 `2k` | 在属性对话框中输入 `2k` | `2k` 进入了 `Search` 过滤框，表格被过滤为空；R 值单元格未改写 | [d7-ui-attempt.log](evidence/c-d7/d7-ui-attempt.log) |
| 重新寻找入口 | 再次用坐标双击 / 长按 R1 | 未命中有效编辑位置，画布出现选择/导线变化、标题带 `*`，但未执行覆盖保存 | [d7-ui-attempt.log](evidence/c-d7/d7-ui-attempt.log) |
| 退出处理 | `File > Quit` 时选择 `Do not Save` | 结果文件 SHA-256 未变；没有形成“修改属性 → 覆盖保存 → 重开”闭环 | [d7-ui-attempt.log](evidence/c-d7/d7-ui-attempt.log) |

**判定**：A3、C2 保持 `待验`。本轮没有把 `2k` 写入 R1，也没有把画布临时变化或另存新副本当作覆盖保存通过证据。

## 4. 与 D4 / D5 的差异

| 项目 | D4 | D5 | D7 |
|---|---|---|---|
| 打开入口 | 系统文件选择器 | 系统选择器 + 应用存储入口 | 应用存储入口 `Open from App Storage...` |
| 文件动作 | 打开、保存失败/取消、损坏文件 | 另存私有目录新副本 `rc-lowpass-d5.xsch`，进程重启后重开 | 另存私有目录新副本 `rc-lowpass-d7-save.xsch`，退出、重启后重开 |
| 文件内容 | 用于异常输入用例 | 新副本写出并可重开 | 新副本退出前后 SHA-256 相同，验证重启不破坏文件 |
| 属性编辑 | 未覆盖 | 未覆盖 | 尝试但未完成有效修改 |

D7 在 D5 的基础上补齐了“另存后退出、重启、重开”的同一会话闭环，并把新副本文件名、大小、路径、PID 与退出前后 SHA-256 一并留证。

## 5. 未覆盖项与结论边界

- **A3 / C2**：未完成有效属性修改，状态保持 `待验`。需要在能稳定命中 R 值单元格的环境下重跑。
- **C3–C6**：未执行仿真。本轮 HAP 不含 ngspice，不声称任何仿真通过。
- **A7 / A8**：D7 只在退出时处理保存提示，未触发写入失败路径；缺陷 C-D4-01（重复空错误框）仍待修复、待复测。
- **候选 HAP `1c189d52…`**：未找到，未安装、未复核，不登记为可用基线。
- **D1 干净安装**：未执行；D7 使用已安装应用，覆盖安装/干净安装仍按原计划留待候选包阶段。
- **图形渲染**：当前截图下元件符号较淡/局部不可见，属性文字完整可读；D7 只验证文件可打开与内容未变，不新增渲染通过结论。

## 6. 本次归档

本轮截图均由 `hdc file recv` 以二进制方式导出到工作区，并已逐张用 PIL 打开及 `verify()` 校验，不再包含此前文本读写造成损坏的图片。

| 文件 | 用途 |
|---|---|
| [D7 记录](MEMBER_C_D7_SAVE_RESTART_REGRESSION.md) | 本记录：环境、步骤、结果、边界 |
| [d7-00-source-opened.png](evidence/c-d7/d7-00-source-opened.png) | 另存前源文档状态 |
| [d7-01-file-menu.png](evidence/c-d7/d7-01-file-menu.png) | File 菜单 |
| [d7-02-saveas-dialog.png](evidence/c-d7/d7-02-saveas-dialog.png) | Save as to App Storage 对话框及文件名 |
| [d7-03-saved-copy.png](evidence/c-d7/d7-03-saved-copy.png) | 新副本另存成功 |
| [d7-04-modified-before-quit.png](evidence/c-d7/d7-04-modified-before-quit.png) | 退出前制造未保存修改 |
| [d7-05-quit-save-prompt.png](evidence/c-d7/d7-05-quit-save-prompt.png) | 退出保存提示 |
| [d7-06-after-quit.png](evidence/c-d7/d7-06-after-quit.png) | 退出后的桌面 |
| [d7-07-restarted.png](evidence/c-d7/d7-07-restarted.png) | 重启后的应用窗口 |
| [d7-08-open-from-app-storage.png](evidence/c-d7/d7-08-open-from-app-storage.png) | 重启后的应用存储打开对话框 |
| [d7-09-saved-copy-selected.png](evidence/c-d7/d7-09-saved-copy-selected.png) | 正确选中保存副本 |
| [d7-10-reopened-saved-copy.png](evidence/c-d7/d7-10-reopened-saved-copy.png) | 重开保存副本且内容完整 |
| [d7-save-before.log](evidence/c-d7/d7-save-before.log) | 退出前文件列表、大小、mtime 与 SHA-256 |
| [d7-save-after.log](evidence/c-d7/d7-save-after.log) | 重启重开后的 PID、文件列表、SHA-256 与内容复核 |
| [d7-hap-check.log](evidence/c-d7/d7-hap-check.log) | HAP 基线与候选包未找到记录 |
| [d7-ui-attempt.log](evidence/c-d7/d7-ui-attempt.log) | A3/C2 尝试过程与未通过原因 |
| [d7-files-before.log](evidence/c-d7/d7-files-before.log) | 此前直接重开链路的前置文件哈希 |
| [d7-files-after.log](evidence/c-d7/d7-files-after.log) | 此前直接重开链路的退出后文件哈希 |
| [d7-pids.log](evidence/c-d7/d7-pids.log) | 此前直接重开链路的 PID 记录 |
| [MEMBER_C_ACCEPTANCE.md](MEMBER_C_ACCEPTANCE.md) | A4、A5、D5、C1 更新；A3、C2 保持待验；C3–C6 状态不变 |
| [MEMBER_C_PLAN.md](MEMBER_C_PLAN.md) | 追加 D7 保存回归进展 |
