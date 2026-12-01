# 成员 C · D8 示例工程与资源路径接通

- 日期：2026-12-01
- 分支：`feature/c-d8-examples-resources`
- 计划项：D8「接通示例工程和资源路径」
- 结论：**通过**。`Help > Example circuits...` 不再打开外部网页，而是列出并打开包内随附的两套样例；元件库、图标与示例三条资源路径在干净安装后均解析到 HAP 内的 `resfile` 目录。

## 1. 环境与产物

| 项目 | 值 |
|---|---|
| 设备 | DevEco Studio 模拟器 `127.0.0.1:5555`，HarmonyOS 7.0.0.107 / API 26 / x86_64 / 2in1 |
| 被测 HAP | `entry-default-unsigned.hap`，34,057,212 字节，SHA-256 `646FA3FBA7FB773C214AD43BEF5D7D26926AD8780F6B9956045B79FD9B5FE36A`（已 rebase 到当前 `main`，含他人在 `mainwindow.cpp` 的 `CANEDA_EMBEDDED_NGSPICE` 分支；本轮按复审意见补了空路径保护后重建） |
| 构建 | `platform/harmonyos/build_caneda_hap.ps1`（Qt for HarmonyOS 5.15.16 + Qwt 6.1.6，x86_64） |
| 安装方式 | `bm uninstall` 后 `hdc install -r`（干净安装），`updateTime=1796114804190`（16:46:44） |
| 启动 | `aa start -a QAbility -b com.caneda.desktop` |
| 进程 | 样例打开验证 PID `3505`；无 samples 变体 PID `6632` |

## 2. 改动

此前 `MainWindow::helpExamples()` 只做一件事：打开 `https://github.com/Caneda/Examples`。鸿蒙包内的样例因此完全没被用上，用户点"示例电路"会被带到浏览器（系统浏览器另开窗口），拿不到任何示例工程。

本轮把示例改由包内资源提供：

| 位置 | 改动 |
|---|---|
| `CMakeLists.txt` | 新增 `SET( EXAMPLESDIR "share/caneda/samples/" )` |
| `config.h.cmake` | 新增 `#cmakedefine EXAMPLESDIR "${CMAKE_INSTALL_PREFIX}/${EXAMPLESDIR}"` |
| `src/global.h` / `src/global.cpp` | 新增 `Caneda::examplesDirectory()`，与 `libDirectory()` 同构；**解析失败时返回空串**（见下） |
| `src/mainwindow.cpp` | `helpExamples()` 改为：递归枚举 `examplesDirectory()` 下的 `*.xsch`，用 `QInputDialog::getItem` 让用户选一个并 `open()`；枚举为空时保留原来的网页兜底 |

`examplesDirectory()` 早期写法是 `toNativeSeparators(canonicalPath() + "/")`。当 `EXAMPLESDIR` 指向的目录不存在时 `canonicalPath()` 返回空串，拼上 `/` 就变成**文件系统根目录**，`helpExamples()` 会随即在 UI 线程上递归扫描整个根目录。按复审意见改为：

```cpp
const QString canonical = CanedaDir.canonicalPath();
if (canonical.isEmpty()) {
    return QString();
}
return QDir::toNativeSeparators(canonical + "/");
```

调用侧原本就有 `!examplesDir.isEmpty() && QDir(examplesDir).exists()` 判空，因此空串直接进入网页兜底分支，不再扫任何目录。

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
| 干净安装后启动，打开 `Help > Example circuits...` | 弹出应用自身的 `Example circuits` 对话框（标题 `Example circuits`、字段 `Open example:`，不是系统文件选择器），下拉框列出 `diode-rectifier/diode-rectifier.xsch` 与 `rc-lowpass/rc-lowpass.xsch`（此前同一操作会拉起浏览器） | [对话框](evidence/c-d8/d8-01-examples-dialog.png) · [下拉列表](evidence/c-d8/d8-02-examples-list.png) |
| 选择 `rc-lowpass/rc-lowpass.xsch` 并确定 | 文档打开，标题 `rc-lowpass.xsch`；`R1 = 1k`、`C1 = 1u`、`PW = 20m / V1 = 0 / V2 = 5 / per = 40m`、`Sim1 tstep=10u tstop=7m` 全部以符号渲染 | [打开结果](evidence/c-d8/d8-03-example-opened.png) |
| 选择 `diode-rectifier/diode-rectifier.xsch` 并确定（同一修正包） | 下拉框默认选中该样例；确定后标题为 `diode-rectifier.xsch`，`V1`（`Va = 10`、`freq = 50`）、`D1`、`R1 = 1k`、`C1 = 470u`、`Sim1`（`tstep = 10u`、`tstop = 60m`）与地符号、`in`/`out` 标号全部以符号渲染 | [选中样例](evidence/c-d8/d8-06-examples-diode-selected.png) · [打开结果](evidence/c-d8/d8-07-diode-opened.png) · [符号放大](evidence/c-d8/d8-08-diode-symbols.png) |
| 元件库路径 | 元件面板显示 `Components / Active / Buffer, Amplifier, Opamp`、`CMOS / Inverter, XOR …` 等分组，库加载正常 | [资源加载](evidence/c-d8/d8-04-resources-loaded.png) |
| **无 `samples/` 时的回退分支**（变体包 `6186DFB3…`，只从修正包删掉 4 个 `samples/*` 条目，`libcaneda.so` 逐字节相同） | 不弹出对话框，系统浏览器打开 `github.com/Caneda/Examples`；关闭浏览器后应用仍为同一 PID，再开 `Help` 菜单立即展开，未出现卡死 | [网页回退](evidence/c-d8/d8-09-no-samples-url-fallback.png) · [返回后仍响应](evidence/c-d8/d8-10-no-samples-responsive.png) |

一次运行日志：`docs/evidence/c-d8/d8-examples-run.log`（首轮）与 `docs/evidence/c-d8/d8-fix-round2-run.log`（本轮，含包哈希、变体包构造方式、步骤与结论）。

## 4. 覆盖安装时的两个现象要分开看

第一次用 `hdc install -r` 覆盖安装（包的 SHA-256 前缀 `1B9399F3…`）后，观察到两件事：**元件只渲染成空框、元件面板几乎为空**，以及**示例入口回退到网页**。二者的原因不能合并，也不能都归到示例入口上。

### 4.1 库树与符号异常：旧 `QSettings`

原因已确认：`QSettings` 里保存的 `libraries/schematic` 仍是上一版包的绝对路径，安装前缀变化后失效，而该配置优先于编译期默认值。`bm uninstall` + 重新安装（清空应用数据）后，库树与符号恢复正常。

证据对比：[旧设置下的空符号](evidence/c-d8/d8-05-stale-settings-empty-symbols.png) → [干净安装后的资源加载](evidence/c-d8/d8-04-resources-loaded.png)。这两张图取自首轮安装，现象与构建版本无关。

### 4.2 示例入口回退网页：**待确认**

示例入口读取的是编译期 `EXAMPLESDIR`，与 `QSettings` 无关，所以不能用 4.1 解释。对当时那份包做的只读核对结果是：

- 该包 `resources/resfile/share/caneda/samples/` 下确有 4 个条目（两套 `.xsch`、`expected.json`、`README.md`）；
- 抽出 `libs/x86_64/libcaneda.so` 后，里面烘入的路径为 `/data/storage/el1/bundle/entry/resources/resfile/share/caneda/samples/`，与本轮修正包中的字符串完全一致。

也就是说，当时那次回退**既不是包内缺 samples，也不是烘入路径不同**，现有材料不足以定位原因。该次观察与库加载失败发生在同一会话内，没有单独隔离复现，因此本轮把它标为**待确认**，不写进通过结论。

安装后的 bundle 目录 `/data/app/el1/bundle/public/com.caneda.desktop` 对 `hdc shell` 返回 `Permission denied`，无法从 shell 侧直接核对安装后的 `resfile` 布局，这一项只能以应用内的枚举结果为准。

本轮另外用一个只删掉 `samples/` 的变体包直接验证了兜底分支本身（§3 末行）：枚举为空时确实拉起 `github.com/Caneda/Examples`，且应用不卡死。这条只证明**回退分支的行为正确**，不等于解释了 4.2 的旧现象。

### 4.3 需要跟进的点

这条与 D2 记录的 R5（库目录编译期绝对路径）相关但性质不同：R5 是打包路径错，4.1 是**升级安装遗留旧设置**。建议在发布说明或升级路径中确认：若安装前缀变化，需清理应用数据或做设置迁移。

## 5. 边界与未覆盖

- 本轮只验证"示例入口可用 + 资源路径解析"，**没有在 HAP 内运行仿真**，C3/C5 仍为 `待验`。
- 无 `samples/` 的回退分支已用变体包装机验证（§3），但桌面构建（未安装 `samples`）未单独回归，判据相同、不做额外结论。
- `helpExamples()` 仍会在 UI 线程枚举示例目录；当前包内只有 4 个文件，开销可忽略。若日后示例数量显著增加，应改为延迟枚举或后台扫描。
- 未处理"打开示例后再另存/编辑"的组合场景，其行为与普通打开文档一致（A5/D7 已覆盖）。

## 6. 本次归档

| 文件 | 用途 |
|---|---|
| `docs/MEMBER_C_D8_EXAMPLES_RESOURCES.md` | 本记录 |
| `docs/evidence/c-d8/d8-examples-run.log` | 首轮包信息、烘入路径、操作步骤与结论 |
| `docs/evidence/c-d8/d8-fix-round2-run.log` | 本轮修正包与无 samples 变体包的运行记录 |
| `docs/evidence/c-d8/d8-01-examples-dialog.png` | `Help > Example circuits...` 对话框 |
| `docs/evidence/c-d8/d8-02-examples-list.png` | 下拉列表中的两套样例 |
| `docs/evidence/c-d8/d8-03-example-opened.png` | 通过示例入口打开的 RC 样例 |
| `docs/evidence/c-d8/d8-04-resources-loaded.png` | 干净安装后库与图标路径正常 |
| `docs/evidence/c-d8/d8-05-stale-settings-empty-symbols.png` | 覆盖安装保留旧设置导致的空符号现象 |
| `docs/evidence/c-d8/d8-06-examples-diode-selected.png` | 示例对话框中选中二极管整流样例 |
| `docs/evidence/c-d8/d8-07-diode-opened.png` | 通过示例入口打开的二极管整流样例 |
| `docs/evidence/c-d8/d8-08-diode-symbols.png` | 上述电路区放大，元件符号与属性值 |
| `docs/evidence/c-d8/d8-09-no-samples-url-fallback.png` | 无 `samples/` 时回退到示例网页 |
| `docs/evidence/c-d8/d8-10-no-samples-responsive.png` | 回退后应用仍响应（Help 菜单可展开） |
| `CMakeLists.txt`、`config.h.cmake`、`src/global.h`、`src/global.cpp`、`src/mainwindow.cpp` | `EXAMPLESDIR` 与示例入口实现 |
