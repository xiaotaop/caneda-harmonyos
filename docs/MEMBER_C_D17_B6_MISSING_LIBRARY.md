# 成员 C · D17 B6 缺库图纸保存数据丢失修复

- 日期：2026-12-10
- 分支：`fix/c-d17-b6-missing-library`
- 工单：[#62 修复 B6 缺库图纸保存时未编辑元件数据丢失](https://github.com/xiaotaop/caneda-harmonyos/issues/62)
- 结论：**B6 已在 D17 鸿蒙 PC 候选包上复现，并在修复包上通过保存、另存、重开复测**。缺库元件现在打开时明确提示；未编辑的缺库元件在删除其他元件后保存仍保留符号名、库引用、标签和全部参数；正常图纸保存重开不受影响。

## 1. 问题与复现

### 1.1 旧候选包上的复现

| 项目 | 值 |
|---|---|
| 包 | `caneda-d17-team-candidate-x86_64.hap`（组长 D17 团队候选包） |
| 源码 | `6ac2829ab22f4869e2d8b332e3f92b0ceaadeb1e`（含 #57、#59，不含本修复） |
| 大小 / SHA-256 | 41,407,724 字节 / `27BFA52E072A02921FB987B215B21283E095469489BEC397A2CC764B5C333A23` |
| 设备 | DevEco Studio 模拟器 `127.0.0.1:15557`，HarmonyOS 7.0.0.107(SP8DEVC00E47R1P3) / API 26 / x86_64 / 2in1 |

在旧候选包中用应用存储对话框打开已经保留 V1 的 `b6-missing-library.xsch`，界面**没有缺库提示**，缺库的 `Voltage Source Pulse` 被替换成位于 (80, 220) 的空元件，画布上只剩标签 `1`；按 `Ctrl+S` 后取回文件，元件变为：

```xml
<component name="" library="" pos="80,220" transform="1,0,0,1,0,0">
    <properties pos="-1,1">
        <property name="label" value="1" visible="true"/>
    </properties>
</component>
```

符号名、库引用、`V1` 标签和 `V1/V2/td/tr/tf/PW/per` 七项参数全部丢失，与 #62 的桌面记录一致。

证据：[打开（无提示，画布出现标签 1）](evidence/c-b6/b6-old-candidate-open.jpeg) · [保存后画面](evidence/c-b6/b6-old-candidate-after-save.jpeg) · [保存后 XML](evidence/c-b6/b6-old-after-save.xsch)（SHA-256 `3ba5a8a3…`）。

### 1.2 根因

`Component::loadData()` 在 `LibraryManager::componentData(name, library)` 返回空时只调用 `readUnknownElement()` 并返回；`FormatXmlSchematic::loadComponents()` 仍然 `new Component()` 后 `scene->addItem()`。于是场景里留下一个没有符号、没有库、属性表只有默认 `label` 的空元件。保存时 `saveComponents()` 按场景条目逐个 `saveData()`，把这个空元件写成 `name="" library=""`，原始 XML 中的名称、库和参数在加载阶段已经被丢弃，无法再写回。

## 2. 修复

### 2.1 缺库元件按原始数据保留

| 文件 | 修改 |
|---|---|
| `src/graphicsscene.h` | 新增 `PreservedProperty` / `PreservedComponent`，在 `GraphicsScene` 保存缺库元件的名称、库、位置、变换、属性组位置和全部属性；新增 `addPreservedComponent()` / `preservedComponents()` / `clearPreservedComponents()` |
| `src/fileformats.cpp` | `loadComponents()` 先查 `LibraryManager::componentData()`；查不到时不再创建空 `Component`，而是用 `readPreservedComponent()` 逐项读入并挂到场景的保留列表 |
| `src/fileformats.cpp` | `saveComponents()` 在真实元件之后按原值写回保留的缺库元件（`writePreservedComponent()`），属性全部按 `name/value/visible` 原样输出 |
| `src/fileformats.cpp` | `loadFromText()` 解析成功后，若保留列表非空，弹出一次 `Missing symbols` 警告，列出缺失的元件与库；其余元件照常进入场景 |

保留数据与用户编辑解耦：删除 R1 只移除场景中的 R1，不会触碰保留列表；保存时再把 V1 原始数据写回。缺库元件不再进入场景，也不会进入网表。

### 2.2 回归检查脚本

新增 `tests/files/check_missing_library_preserve.py`：不依赖 Caneda 构建，直接比较修复前后两份 XML，断言缺库元件的 `pos`、`transform`、`label` 和全部属性一致，并可断言被删除的元件已消失。CI 的桌面构建步骤不运行该脚本，但可在任意环境手工复算。

## 3. 修复包与复测

| 项目 | 值 |
|---|---|
| 文件 | `entry-default-unsigned.hap` |
| 大小 | 41,532,273 字节 |
| SHA-256 | `86B02F95300EB10333CFCFC3D512CDC47E470EAE0C6B5DF31E31A93BC39BB2B8` |
| 源码 | 本分支，基于 `main` `c98224b9`；改动仅 `src/fileformats.cpp`、`src/graphicsscene.h` 与新增检查脚本 |
| 构建 | `platform/harmonyos/build_caneda_hap.ps1`（Qt for HarmonyOS x86_64 + Qwt + ngspice stage） |
| 安装 | `hdc -t 127.0.0.1:15557 install -r <hap>` → `install bundle successfully.`，`updateTime=1796885511397` |
| 测试样例 | 包内 `samples/b6-missing-library.xsch`（由 `tests/files/corrupt/missing-library.xsch` 复制，仅用于本轮复测包；正式发布包不包含负例样例） |

复测步骤与结果：

| 步骤 | 结果 | 证据 |
|---|---|---|
| 打开包内缺库样例 | 弹出 `Missing symbols`，正文为 `Voltage Source Pulse (library MissingLib was not found)`；关闭后 R1、C1、Sim1 正常显示 | [警告](evidence/c-b6/b6-01-warning.jpeg) · [关闭后画布](evidence/c-b6/b6-02-opened.jpeg) |
| `File > Save as to App Storage...` 写出新副本 | 覆盖旧副本确认后写出 3,578 字节；副本中 V1 名称、库、标签、位置和七项参数全部保留 | [另存对话框](evidence/c-b6/b6-03-saveas-dialog.jpeg) · [覆盖确认](evidence/c-b6/b6-04-overwrite.jpeg) · [另存后 XML](evidence/c-b6/b6-after-saveas.xsch) |
| 在副本上删除 R1 后 `Ctrl+S` | 标题由 `*` 恢复为无修改标记；文件 2,798 字节，R1 消失，V1 数据不变 | [删除后](evidence/c-b6/b6-07-after-delete.jpeg) · [保存后](evidence/c-b6/b6-08-after-save.jpeg) · [保存后 XML](evidence/c-b6/b6-after-save.xsch) |
| 关闭后从应用存储重新打开保存结果 | 再次提示缺库；关闭提示后 R1 不再出现，C1、Sim1 正常，标题无 `*` | [重开提示](evidence/c-b6/b6-10-reopen-warning.jpeg) · [重开后画布](evidence/c-b6/b6-11-reopen-verified.jpeg) |
| 抽测正常图纸 | 打开 `rc-lowpass.xsch`，`Ctrl+S` 后重开，R1/C1/V1/Sim1 与参数完整，文件 SHA-256 仍为 `f9c4f36c…` | [正常图纸打开](evidence/c-b6/b6-12-rc-open.jpeg) · [保存重开](evidence/c-b6/b6-13-rc-reopen.jpeg) · [保存后 XML](evidence/c-b6/b6-rc-after-save.xsch) |

XML 逐字段核对（`check_missing_library_preserve.py`）：

```
kept component: Voltage Source Pulse / MissingLib
  pos=80,220 transform=1,0,0,1,0,0 label=V1
  properties=8: label=V1, V1=0, V2=5, td=1m, tr=1u, tf=1u, PW=20m, per=40m
PASS: unresolved component preserved across save
```

- 另存结果：`docs/evidence/c-b6/b6-check-saveas.log`（`PASS`）
- 删除 R1 后保存结果：`docs/evidence/c-b6/b6-check-after-save.log`（`PASS`）
- 原始样例 SHA-256 `c78b8b7c…`，另存后 `f68802b9…`，删除 R1 后保存 `13e8a4f2…`，详见 `docs/evidence/c-b6/b6-env-hashes.log`。

## 4. 结论边界

- **B6 修复通过设备复测**：缺库提示、未编辑元件数据保留、保存/另存/重开三条路径均验证；正常图纸保存重开抽测通过。
- **另存成功后重开同一缺库图纸会再次提示**：`saveAsTo()` 保存成功后调用 `open(fileName)` 重新加载，因此缺库警告会再出现一次；这是显式提示，不影响保存结果。
- **本轮候选包含负例样例**：为了让模拟器能在无共享可写目录、shell 无法写入应用沙箱的条件下打开缺库图纸，复测包把 `missing-library.xsch` 放在 `samples/`；正式发布包应从 `tests/files/samples` 之外构建，不随包下发该负例。
- **未覆盖**：网表中缺库元件仍被跳过（与修复前一致）；缺库元件无法在画布上定位或编辑，本轮不改变该交互；批量保存路径未单独触发。
- 成员 A 的独立复测仍待进行；正式签名、AGC 上传与上架由组长完成。
