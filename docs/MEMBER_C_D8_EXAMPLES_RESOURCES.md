# 成员 C · D8 示例工程与资源路径接通

- 日期：2026-12-01
- 分支：`feature/c-d8-examples-resources`
- 计划项：D8「接通示例工程和资源路径」
- 结论：**通过**。`Help > Example circuits...` 不再打开外部网页，而是列出并打开包内随附的两套样例；元件库、图标与示例三条资源路径在干净安装后均解析到 HAP 内的 `resfile` 目录。

## 1. 环境与产物

| 项目 | 值 |
|---|---|
| 设备 | DevEco Studio 模拟器 `127.0.0.1:5555`，HarmonyOS 7.0.0.107 / API 26 / x86_64 / 2in1 |
| 被测 HAP | `entry-default-unsigned.hap`，34,054,044 字节，SHA-256 `A545F60A6492A955F872EFB7BBB72A101F81E9D2AE5A069795DD3FF9A0E51708`（已 rebase 到当前 `main`，含他人在 `mainwindow.cpp` 的 `CANEDA_EMBEDDED_NGSPICE` 分支） |
| 构建 | `platform/harmonyos/build_caneda_hap.ps1`（Qt for HarmonyOS 5.15.16 + Qwt 6.1.6，x86_64） |
| 安装方式 | `bm uninstall` 后 `hdc install -r`（干净安装），`updateTime=1796097056063` |
| 进程 | 验证结束时 PID `16615` |

## 2. 改动

此前 `MainWindow::helpExamples()` 只做一件事：打开 `https://github.com/Caneda/Examples`。鸿蒙包内的样例因此完全没被用上，用户点"示例电路"会被带到浏览器（系统浏览器另开窗口），拿不到任何示例工程。

本轮把示例改由包内资源提供：

| 位置 | 改动 |
|---|---|
| `CMakeLists.txt` | 新增 `SET( EXAMPLESDIR "share/caneda/samples/" )` |
| `config.h.cmake` | 新增 `#cmakedefine EXAMPLESDIR "${CMAKE_INSTALL_PREFIX}/${EXAMPLESDIR}"` |
| `src/global.h` / `src/global.cpp` | 新增 `Caneda::examplesDirectory()`，与 `libDirectory()` 同构 |
| `src/mainwindow.cpp` | `helpExamples()` 改为：递归枚举 `examplesDirectory()` 下的 `*.xsch`，用 `QInputDialog::getItem` 让用户选一个并 `open()`；枚举为空时保留原来的网页兜底 |

路径来源与包内布局一致：`build_caneda_hap.ps1` 以 `-DCMAKE_INSTALL_PREFIX=/data/storage/el1/bundle/entry/resources/resfile` 配置，并把安装出的 `share/caneda` 与 `tests/files/samples` 一并放到 `resfile/share/caneda/` 下，因此编译期烘入的 `EXAMPLESDIR` 就是包内真实位置。

`libcaneda.so` 中确认的三条路径：

```
/data/storage/el1/bundle/entry/resources/resfile/share/caneda/libraries/
/data/storage/el1/bundle/entry/resources/resfile/share/caneda/images/
/data/storage/el1/bundle/entry/resources/resfile/share/caneda/samples/
```

## 3. 设备验证

| 步骤 | 结果 | 证据 |
|---|---|---|
| 干净安装后启动，打开 `Help > Example circuits...` | 弹出 `Example circuits` 对话框，下拉框列出 `diode-rectifier/diode-rectifier.xsch` 与 `rc-lowpass/rc-lowpass.xsch`（此前同一操作会拉起浏览器） | [对话框](evidence/c-d8/d8-01-examples-dialog.png) · [下拉列表](evidence/c-d8/d8-02-examples-list.png) |
| 选择 `rc-lowpass/rc-lowpass.xsch` 并确定 | 文档打开，标题 `rc-lowpass.xsch`；`R1 = 1k`、`C1 = 1u`、`PW = 20m / V1 = 0 / V2 = 5 / per = 40m`、`Sim1 tstep=10u tstop=7m` 全部以符号渲染 | [打开结果](evidence/c-d8/d8-03-example-opened.png) |
| 元件库路径 | 元件面板显示 `Components / Active / Buffer, Amplifier, Opamp`、`CMOS / Inverter, XOR …` 等分组，库加载正常 | [资源加载](evidence/c-d8/d8-04-resources-loaded.png) |

一次运行日志：`docs/evidence/c-d8/d8-examples-run.log`（含包哈希、安装时间、烘入路径、步骤与结论）。

## 4. 验证中发现的问题：覆盖安装会保留旧设置

第一次用 `hdc install -r` 覆盖安装（当时的 rebase 前包 `1B9399F3…`）后，样例文件能打开，但**元件只渲染成空框**、元件面板几乎为空、`Example circuits` 也回退到网页。原因是 `QSettings` 里保存的 `libraries/schematic` 仍是上一版包的绝对路径（安装前缀变化后失效），而该配置优先于编译期默认值。

`bm uninstall` + 重新安装后，库树与示例列表同时恢复正常（见 [旧设置下的空符号](evidence/c-d8/d8-05-stale-settings-empty-symbols.png) 与 [资源加载](evidence/c-d8/d8-04-resources-loaded.png) 的对比；这两张图取自该次 rebase 前的安装，现象与构建版本无关）。

rebase 到当前 `main` 并重新构建后（`A545F60A…`），干净安装下重复了同一套验证，`Help > Example circuits...` 仍正确列出两套样例并打开 RC 样例（§3 的截图全部来自这个最终包）。

这条与 D2 记录的 R5（库目录编译期绝对路径）相关，但性质不同：R5 是打包路径错，本次是**升级安装遗留旧设置**。建议在发布说明或升级路径中确认：若安装前缀变化，需清理应用数据或做设置迁移。

## 5. 边界与未覆盖

- 本轮只验证"示例入口可用 + 资源路径解析"，**没有在 HAP 内运行仿真**，C3/C5 仍为 `待验`。
- 桌面构建若未安装 `samples` 目录，`helpExamples()` 仍走原网页兜底；未在桌面回归该分支。
- 未处理"打开示例后再另存/编辑"的组合场景，其行为与普通打开文档一致（A5/D7 已覆盖）。

## 6. 本次归档

| 文件 | 用途 |
|---|---|
| `docs/MEMBER_C_D8_EXAMPLES_RESOURCES.md` | 本记录 |
| `docs/evidence/c-d8/d8-examples-run.log` | 包信息、烘入路径、操作步骤与结论 |
| `docs/evidence/c-d8/d8-01-examples-dialog.png` | `Help > Example circuits...` 对话框 |
| `docs/evidence/c-d8/d8-02-examples-list.png` | 下拉列表中的两套样例 |
| `docs/evidence/c-d8/d8-03-example-opened.png` | 通过示例入口打开的 RC 样例 |
| `docs/evidence/c-d8/d8-04-resources-loaded.png` | 干净安装后库与图标路径正常 |
| `docs/evidence/c-d8/d8-05-stale-settings-empty-symbols.png` | 覆盖安装保留旧设置导致的空符号现象 |
| `CMakeLists.txt`、`config.h.cmake`、`src/global.h`、`src/global.cpp`、`src/mainwindow.cpp` | `EXAMPLESDIR` 与示例入口实现 |
