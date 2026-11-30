# 成员 C · D7 保存、退出、重启与打开回归

- 日期：2026-11-30
- 分支：`feature/c-d7-save-restart-regression`
- 计划项：D7「回归保存、退出、重启和打开」
- 被测包：D5 final HAP `com.caneda.desktop` 1.0.0，SHA-256 `e18dea274b17489dc0331236aa8a1befe5751af9cc3c837c8169e68f9c49a756`
- 设备：DevEco Studio 模拟器 `127.0.0.1:5557`，HarmonyOS 7.0.0.107 / API 26 / x86_64 / 2in1
- 结论：**退出 → 重启 → 从应用私有目录重开已有工程**主链路通过；文件 SHA-256 前后未变。A3（覆盖保存）与 C2（样例编辑）未完成有效属性修改，保持 `待验`。候选 HAP `1c189d52…` 本轮未找到，未安装、未测试。

## 1. 环境与基线

| 项目 | 值 | 证据 |
|---|---|---|
| 已安装 HAP | `com.caneda.desktop` 1.0.0，`e18dea27…`，32,047,426 字节，`installTime=1795666416313`，`updateTime=1795846406226` | [d7-hap-check.log](evidence/c-d7/d7-hap-check.log) |
| 候选 HAP `1c189d52…` | 计划中提到的 `official-build/.../entry-default-unsigned.hap` 未在 `D:\`、`D:\dsh_project`、桌面、下载、文档下找到；本轮未安装、未测试 | [d7-hap-check.log](evidence/c-d7/d7-hap-check.log) |
| 私有目录文件 | `/data/app/el2/100/base/com.caneda.desktop/files/rc-lowpass.xsch` 与 `rc-lowpass-d5.xsch`，两者 SHA-256 均为 `c1f46aebd0f8168d2f87a1f44e309d0b994973654ec3ae7a93f35a8d52afeaaf` | [d7-files-before.log](evidence/c-d7/d7-files-before.log) |

D7 以已安装的 D5 final HAP 为唯一实测基线。计划中的 `1c189d52…` 包来源未确认且当前机器上不存在，不能作为 D7 结论依据，也不能登记为 Alpha 基线。

## 2. 主链路执行与结果

| 步骤 | 操作 | 结果 | 证据 |
|---|---|---|---|
| S0 | 初始状态：应用 PID 4067，`rc-lowpass.xsch` 已打开且标题带 `*`，弹出 `Save Documents` 提示；选择 `Cancel` | 文件 SHA-256 未变，未把历史未保存状态写入文件 | [初始提示](evidence/c-d7/d7-01-initial-save-prompt.jpeg) · [取消后](evidence/c-d7/d7-01-cancel-save-prompt.jpeg) |
| S1 | 打开 `File` 菜单 | `Open from App Storage...`、`Save`、`Save as to App Storage...`、`Quit` 均可见 | [File 菜单](evidence/c-d7/d7-04-file-menu.jpeg) |
| S2 | `File > Quit`，在 `Save Documents` 提示中选择 `Do not Save` | `pidof com.caneda.desktop` 无输出，进程退出；文件 SHA-256 未变 | [退出提示](evidence/c-d7/d7-05-quit-save-prompt.jpeg) · [退出后](evidence/c-d7/d7-06-after-quit.jpeg) |
| S3 | `aa start -a QAbility -b com.caneda.desktop` 重启应用 | PID 4067 → 16556，主窗口正常启动 | [重启后](evidence/c-d7/d7-07-restarted.jpeg) · [PID 记录](evidence/c-d7/d7-pids.log) |
| S4 | `File > Open from App Storage...`，对话框列出 `rc-lowpass.xsch` 与 `rc-lowpass-d5.xsch`；选中前者并点击 `Open` | 文件成功打开，标题为 `rc-lowpass.xsch`，无 `*`，未出现错误提示 | [应用存储对话框](evidence/c-d7/d7-09-appstorage-open-dialog.jpeg) · [重开结果](evidence/c-d7/d7-11-reopened-rc-lowpass.jpeg) |
| S5 | 复核私有目录文件哈希 | 与 D7 开始前逐字一致，确认本轮没有覆盖保存，也没有污染样例文件 | [文件前后](evidence/c-d7/d7-files-before.log) · [文件后](evidence/c-d7/d7-files-after.log) |

**判定**：D7 主链路「退出 → 重启 → 打开」通过。重开后可读到 `R = 1k`、`C = 1u`、`PW = 20m`、`V1 = 0`、`V2 = 5`、`per = 40m`、`Sim1 tstep=10u / tstop=7m` 等属性文字；元件符号在当前截图缩放下较淡，D7 不新增图形渲染通过结论，C1 仍以 D3 证据为准。

## 3. A3 / C2 属性编辑尝试（未通过）

| 尝试 | 操作 | 结果 | 证据 |
|---|---|---|---|
| 属性对话框 | 打开 R1 属性对话框，表格显示 `R = 1k` | 入口可用，但未完成有效修改 | [属性对话框](evidence/c-d7/d7-21-properties-dialog.png) |
| 输入 `2k` | 在属性对话框中输入 `2k` | `2k` 进入了 `Search` 过滤框，表格被过滤为空；R 值单元格未改写 | [误输入搜索框](evidence/c-d7/d7-27-property-search-miss.png) |
| 重新寻找入口 | 再次用坐标双击 / 长按 R1 | 未命中有效编辑位置，画布出现选择/导线变化、标题带 `*`，但未执行 `Save` | [双击未命中](evidence/c-d7/d7-13-properties-entry-miss.jpeg) · [长按未命中](evidence/c-d7/d7-14-properties-longclick-miss.jpeg) · [过程记录](evidence/c-d7/d7-ui-attempt.log) |
| 退出处理 | `File > Quit` 时选择 `Do not Save` | 结果文件 SHA-256 未变；没有形成“修改 → 覆盖保存 → 重开”闭环 | [退出提示](evidence/c-d7/d7-05-quit-save-prompt.jpeg) · [文件后](evidence/c-d7/d7-files-after.log) |

**判定**：A3、C2 保持 `待验`。本轮不声称 R1 已改为 2 kΩ，也不把误输入搜索框或画布临时变化作为通过证据。

## 4. 与 D4 / D5 的差异

| 项目 | D4 | D5 | D7 |
|---|---|---|---|
| 打开入口 | 系统文件选择器 | 系统选择器 + 新增应用存储入口 | 应用存储入口 `Open from App Storage...` |
| 文件动作 | 打开、保存失败/取消、损坏文件 | 另存到私有目录的新副本 `rc-lowpass-d5.xsch`，进程重启后重开 | 不另存、不修改；直接重开已有 `rc-lowpass.xsch` |
| 文件内容 | 用于异常输入用例 | 新副本写出并与源文件同哈希 | 前后哈希一致，验证退出重启不破坏文件 |
| 属性编辑 | 未覆盖 | 未覆盖 | 尝试但未完成有效修改 |

D7 的价值在于把 D5 的“重启后能打开私有目录副本”推进为“在最新一次会话中退出、重启、再从应用存储入口打开同一文件”，并确认该过程没有隐式写回。

## 5. 未覆盖项与结论边界

- **A3 / C2**：未完成有效属性修改，状态保持 `待验`。需要在能稳定命中 R 值单元格的环境下重跑。
- **C3–C6**：未执行仿真。本轮 HAP 不含 ngspice，不声称任何仿真通过。
- **A7 / A8**：D7 只在退出时处理保存提示，未触发写入失败路径；缺陷 C-D4-01（重复空错误框）仍待修复、待复测。
- **候选 HAP `1c189d52…`**：未找到，未安装、未复核，不登记为可用基线。
- **D1 干净安装**：未执行；D7 使用已安装应用，覆盖安装/干净安装仍按原计划留待候选包阶段。
- **图形渲染**：当前截图下元件符号较淡/局部不可见，属性文字完整可读；D7 只验证文件可打开与内容未变，不新增渲染通过结论。

## 6. 本次归档

| 文件 | 用途 |
|---|---|
| [D7 记录](MEMBER_C_D7_SAVE_RESTART_REGRESSION.md) | 本记录：环境、步骤、结果、边界 |
| [d7-files-before.log](evidence/c-d7/d7-files-before.log) | D7 开始前私有目录文件哈希 |
| [d7-files-after.log](evidence/c-d7/d7-files-after.log) | D7 结束后私有目录文件哈希 |
| [d7-pids.log](evidence/c-d7/d7-pids.log) | 退出、重启前后 PID 记录 |
| [d7-hap-check.log](evidence/c-d7/d7-hap-check.log) | HAP 基线与候选包未找到记录 |
| [d7-ui-attempt.log](evidence/c-d7/d7-ui-attempt.log) | A3/C2 尝试过程与未通过原因 |
| [evidence/c-d7/](evidence/c-d7/) | 本次截图与文本证据目录 |
| [MEMBER_C_ACCEPTANCE.md](MEMBER_C_ACCEPTANCE.md) | A4 追加 D7 复测；A3、C2 补卡点；C1 补重开证据；C3–C6 状态不变 |
| [MEMBER_C_PLAN.md](MEMBER_C_PLAN.md) | 追加 D7 进展 |