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
| `src/graphicsscene.cpp` | `componentLabelSuffix()` 同时扫描保留元件的 `label`，把它们的位号纳入自动编号；缺库 V1 存在时，新放置的电压源得到 V2，不会重复 V1 |

保留数据与用户编辑解耦：删除 R1 只移除场景中的 R1，不会触碰保留列表；保存时再把 V1 原始数据写回。缺库元件不进入场景，但其位号仍占用；恢复库后两个元件不会生成重名 SPICE 元件。

### 2.2 回归检查脚本

新增 `tests/files/check_missing_library_preserve.py`：不依赖 Caneda 构建，直接比较修复前后两份 XML，断言缺库元件的 `pos`、`transform`、`label` 和全部属性一致，并检查保存结果中不存在重复位号；也可断言被删除的元件已消失。CI 的桌面构建步骤不运行该脚本，但可在任意环境手工复算。

## 3. 修复包与复测

| 项目 | 值 |
|---|---|
| 文件 | `entry-default-unsigned.hap` |
| 大小 | 41,533,505 字节 |
| SHA-256 | `BC457C84A990ADEB90AFECD2D85BA48BE899109240A101F55F04BA9978504076` |
| 源码 | 本分支，基于 `main` `c98224b9`；改动 `src/fileformats.cpp`、`src/graphicsscene.h`、`src/graphicsscene.cpp` 与新增检查脚本 |
| 构建 | `platform/harmonyos/build_caneda_hap.ps1`（Qt for HarmonyOS x86_64 + Qwt + ngspice stage） |
| 安装 | `hdc -t 127.0.0.1:15557 install <hap>` → `install bundle successfully.`，`updateTime=1796891605220` |
| 测试样例 | 包内 `samples/b6-missing-library.xsch`（由 `tests/files/corrupt/missing-library.xsch` 复制，仅用于本轮复测包；正式发布包不包含负例样例） |

复测步骤与结果：

| 步骤 | 结果 | 证据 |
|---|---|---|
| 打开包内缺库样例 | 弹出 `Missing symbols`，正文为 `Voltage Source Pulse (library MissingLib was not found)`；关闭后 R1、C1、Sim1 正常显示 | [警告](evidence/c-b6/b6-01-warning.jpeg) · [关闭后画布](evidence/c-b6/b6-02-opened.jpeg) |
| `File > Save as to App Storage...` 写出新副本 | 覆盖旧副本确认后写出 3,578 字节；副本中 V1 名称、库、标签、位置和七项参数全部保留 | [另存对话框](evidence/c-b6/b6-03-saveas-dialog.jpeg) · [覆盖确认](evidence/c-b6/b6-04-overwrite.jpeg) · [另存后 XML](evidence/c-b6/b6-after-saveas.xsch) |
| 在副本上删除 R1 后 `Ctrl+S` | 标题由 `*` 恢复为无修改标记；文件 2,798 字节，R1 消失，V1 数据不变 | [删除后](evidence/c-b6/b6-07-after-delete.jpeg) · [保存后](evidence/c-b6/b6-08-after-save.jpeg) · [保存后 XML](evidence/c-b6/b6-after-save.xsch) |
| 关闭后从应用存储重新打开保存结果 | 再次提示缺库；关闭提示后 R1 不再出现，C1、Sim1 正常，标题无 `*` | [重开提示](evidence/c-b6/b6-10-reopen-warning.jpeg) · [重开后画布](evidence/c-b6/b6-11-reopen-verified.jpeg) |
| 抽测正常图纸 | 打开 `rc-lowpass.xsch`，`Ctrl+S` 后重开，R1/C1/V1/Sim1 与参数完整，文件 SHA-256 仍为 `f9c4f36c…`（上一构建抽测；位号补丁不涉及该路径） | [正常图纸打开](evidence/c-b6/b6-12-rc-open.jpeg) · [保存重开](evidence/c-b6/b6-13-rc-reopen.jpeg) · [保存后 XML](evidence/c-b6/b6-rc-after-save.xsch) |
| 在缺库副本上新增可用电压源 | Quick Insert 放置 `Voltage Source`，新元件自动编号为 **V2**（`Vdc=5`）；缺库 V1 仍为 V1 | [新电压源 V2](evidence/c-b6/b6-designator-14-v2.jpeg) · [保存后画面](evidence/c-b6/b6-designator-16-saved2.jpeg) |
| 保存两电压源结果 | 文件 4,301 字节，包含 `Voltage Source / Sources / V2` 与 `Voltage Source Pulse / MissingLib / V1`，无重复位号 | [两电压源 XML](evidence/c-b6/b6-two-sources.xsch) · [检查输出](evidence/c-b6/b6-check-two-sources.log) |
| 恢复库后重开 | 在临时测试包中加入 `MissingLib` 与两电压源样例后重开，V1、V2 均解析并显示，位号分别为 V1、V2 | [恢复库重开](evidence/c-b6/b6-restored-library-open.jpeg) |

XML 逐字段核对（`check_missing_library_preserve.py`）：

```
labels in saved file: V2, R1, C1, Sim1, V1
kept component: Voltage Source Pulse / MissingLib
  pos=80,220 transform=1,0,0,1,0,0 label=V1
  properties=8: label=V1, V1=0, V2=5, td=1m, tr=1u, tf=1u, PW=20m, per=40m
PASS: unresolved component preserved across save
```

- 另存结果：`docs/evidence/c-b6/b6-check-saveas.log`（`PASS`）
- 删除 R1 后保存结果：`docs/evidence/c-b6/b6-check-after-save.log`（`PASS`）
- 两电压源结果：`docs/evidence/c-b6/b6-check-two-sources.log`（`PASS`，标签 `V2, R1, C1, Sim1, V1`，无重复）
- 原始样例 SHA-256 `c78b8b7c…`，另存后 `f68802b9…`，删除 R1 后保存 `96db5cbf…`，两电压源保存 `b2ff2d1b…`，详见 `docs/evidence/c-b6/b6-env-hashes.log`。

### 3.1 恢复库重开测试包

为验证“恢复原库后重开”，另建一个临时测试包（不入正式候选）：

| 项目 | 值 |
|---|---|
| 文件 | `caneda-b6-restored-library-retest-x86_64.hap` |
| 大小 / SHA-256 | 41,542,487 字节 / `FA4EDCE113E03FB64881ABADF8EAEB0BFB99D185C007D5F93491BB5F7AE4D01F` |
| 与候选差异 | 仅测试用：加入 `components/missinglib` 库（库名 `MissingLib`，含 `Voltage Source Pulse`）、在默认库列表中加载该目录、加入 `samples/b6-two-sources.xsch` |
| 结果 | 卸载重装后打开两电压源样例，V1、V2 均正常解析显示，无缺库提示 |

## 4. 结论边界

- **B6 修复通过设备复测**：缺库提示、未编辑元件数据保留、保存/另存/重开三条路径均验证；新增元件位号避让与恢复库重开通过；正常图纸保存重开抽测通过。
- **位号避让范围**：只在放置新元件时把保留元件的标签纳入 `componentLabelSuffix()`；用户手工改标签仍可能出现重名，属既有行为，不在本工单范围。
- **另存成功后重开同一缺库图纸会再次提示**：`saveAsTo()` 保存成功后调用 `open(fileName)` 重新加载，因此缺库警告会再出现一次；这是显式提示，不影响保存结果。
- **候选包含负例样例**：为了让模拟器能在无共享可写目录、shell 无法写入应用沙箱的条件下打开缺库图纸，复测包把 `missing-library.xsch` 放在 `samples/`；正式发布包应从 `tests/files/samples` 之外构建，不随包下发该负例。
- **恢复库重开使用独立临时包**：`MissingLib` 与两电压源样例只存在于 §3.1 的测试包，不进入候选与正式发布包。
- **未覆盖**：网表中缺库元件仍被跳过（与修复前一致）；缺库元件无法在画布上定位或编辑，本轮不改变该交互；批量保存路径未单独触发。
- 成员 A 的独立复测仍待进行；正式签名、AGC 上传与上架由组长完成。
