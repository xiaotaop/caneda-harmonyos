# 成员 C · D18 材料与包内功能一致性复核

- 日期：2026-12-11
- 分支：`docs/c-d18-material-package-audit`
- 计划项：D18「复核材料与包内功能一致」
- 结论：**商店文案与开源清单已按 D18 ARM64 Release APP 和已合并修复更新**；发现并修正多处过期表述。Release APP 已核验为 `release`/`debug=false` 且含 #64；重签名 APP `2A92BF9E…` 已通过验签并完成文件传输，AGC 入库与 ARM64 运行仍待确认。

## 1. 复核对象

| 包 | 大小 | SHA-256 | 用途 |
|---|---|---|---|
| `caneda-d17-team-candidate-x86_64.hap` | 41,407,724 | `27BFA52E072A02921FB987B215B21283E095469489BEC397A2CC764B5C333A23` | 组长 D17 团队 x86_64 Debug 候选 |
| `caneda-1.0.0-arm64-v8a-preview-debug.hap` | 41,372,736 | `41330701772D123D48900F9A43DF793E52529D3FDBA5094842A613CED299EC35` | 组长 D17 ARM64 Debug 预览包 |
| `caneda-1.0.0-arm64-v8a-d18-unsigned.app` | 16,782,837 | `B4174E564B446D5F2DEA16AE491CAE8F94E8AA89906D177BD96773F6CDE78188` | 组长 D18 ARM64 未签名 Release APP（提审方向） |
| `entry-default.hap`（上项内嵌） | 41,364,043 | `C33285D92E9D2F3986683BA188306B4C10DDAA32BE236BE0E07801C59375451E` | Release HAP，`debug=false`，含 #64 |
| `caneda-1.0.0-arm64-v8a-d18-b6-test-debug.hap` | 41,402,876 | `010FA1C7C56884745F953A647991E4DB37503BBE060A6DCF59C0B99C6E65D572` | ARM64 B6 复测 HAP；与内嵌 HAP 的库/资源一致，另含缺库负例 |
| `entry-default-unsigned.hap`（B6 修复包） | 41,533,505 | `BC457C84A990ADEB90AFECD2D85BA48BE899109240A101F55F04BA9978504076` | C 的 #62 修复包，x86_64 Debug，含缺库负例 |

包名均为 `com.caneda.desktop`，版本 `1.0.0 (1000000)`，`minAPIVersion=targetAPIVersion=260000026`（API 26）。

### 1.1 发布签名与传输状态

- **重签名 APP**：组长提供 D18 重签名 APP，SHA-256 `2A92BF9E7B23F8C99472EDF68C3EF3C5449BAE18D47B45AE4D3633497EB3BBC6`，包名 `com.caneda.desktop`、版本 `1.0.0 (1000000)`、构建号 `1`；已通过华为 SDK 外层 APP 验签与 `release` / `app_gallery` Profile 核验，签名前后 344 个条目逐字节一致。DevEco 日志于北京时间 14:55:05 记录文件传输成功。
- **未签名 APP 基线**：`caneda-1.0.0-arm64-v8a-d18-unsigned.app`（`B4174E56…`）保留为取证基线，本记录的包内结构均以该未签名 APP 及内嵌 HAP 为准。
- **待确认**：AGC 入库、合法性校验与 ARM64 模拟器/设备运行复测。重签名 APP 的 SHA 与验签结果由组长提供，C 未独立持有该文件复算。

## 2. 包体元数据对比

| 项目 | x86_64 团队 Debug | ARM64 预览 Debug | ARM64 D18 Release APP（内嵌 HAP） | 结论 |
|---|---|---|---|---|
| 架构 | `libs/x86_64/` 15 个 `.so` | `libs/arm64-v8a/` 15 个 `.so` | `libs/arm64-v8a/` 15 个 `.so` | 两架构库闭包一致 |
| `module.deviceTypes` | `tablet`, `2in1` | `2in1` | `2in1` | 上架方向为 ARM64 `2in1`；x86 Debug 的 tablet 声明不进入提审包 |
| `app.debug` / `buildMode` | `true` / `debug` | `true` / `debug` | **`false` / `release`** | D18 APP 已是 Release 构建，仍待签名 |
| `app.vendor` | `example` | 未设置 | 未设置 | `vendor` 可为可选字段，**与 AGC 发布主体分开记录**；不得把 `example` 当作发布主体 |
| 权限数 | 18 | 8 | 8 | 提审权限以 ARM64 Release APP 的 8 项为准 |
| 官方样例 | 2 套 + `expected.json` + `README.md` | 同左 | 同左 | 内容一致（见 §6） |
| B6 修复 | 无 | 无（构建早于 #64） | **有（含 #64）** | 提审包已含 B6；ARM64 模拟器运行待做 |

## 3. 权限对比

ARM64 Release APP（内嵌 HAP）的 8 项：

`SYSTEM_FLOAT_WINDOW`、`FILE_ACCESS_PERSIST`、`PRINT`、`PREPARE_APP_TERMINATE`、`STORE_PERSISTENT_DATA`、`INTERNET`、`READ_PASTEBOARD`、`GET_FILE_ICON`。

x86_64 调试包另有 10 项模板默认权限：`CAMERA`、`MICROPHONE`、`CUSTOM_SCREEN_CAPTURE`、`ACCELEROMETER`、`GYROSCOPE`、`LOCATION`、`APPROXIMATELY_LOCATION`、`GET_WIFI_INFO`、`ACCESS_BLUETOOTH`、`DISTRIBUTED_DATASYNC`。

**修正**：商店文案的权限表原来的「18 项」来自 x86 调试包，已改为以 ARM64 发布候选的 8 项为准，并注明 x86 调试包的额外权限不进入上架包。

## 4. 随包许可证核对

D18 Release APP 内嵌 HAP 的 `resources/resfile/share/caneda/licenses/`（D17 ARM64 预览包为同一集合）：

| 文件 | 大小 | 覆盖组件 |
|---|---|---|
| `QtBase-LGPL-3.0.txt` | 8,173 | Qt Core/Gui/Widgets/Network/Concurrent/OpenGL/PrintSupport |
| `QtBase-GPL-3.0.txt` | 35,147 | Qt 双许可的 GPL 分支 |
| `QtSvg-LGPL-3.0.txt` | 8,174 | Qt SVG |
| `QtSvg-GPL-3.0.txt` | 35,147 | Qt SVG 双许可的 GPL 分支 |
| `Qwt-6.1.6-COPYING.txt` | 27,946 | Qwt 6.1.6 |
| `HarmonyOS-Native-SDK-NOTICE.txt` | 1,251,589 | Native SDK 与 libc++/LLVM 运行时 |
| `COPYING` | 18,341 | Caneda（GPL-2.0） |
| `NGSPICE-COPYING` | 45,714 | ngspice 47 |

x86_64 团队候选包内只有 `COPYING`（18,341 字节）与 `NGSPICE-COPYING`（45,714 字节），没有 Qt/Qwt/SDK 许可证文本；x86_64 B6 修复包同样只有这两份。

**结论**：**ARM64 Release APP 的 Qt/Qwt/libc++ 许可证文本缺口已补齐**；x86_64 Debug 包仍未带，若 x86 包不作为上架包分发，可不阻塞上架，但需在交付说明中写明。

`HarmonyOS-Native-SDK-NOTICE.txt` 的 LLVM/libc++ 部分**同时收录 Apache-2.0 WITH LLVM-exception 与 Legacy LLVM License 两种文本**（各出现 2 次与 30 次）。仅凭 NOTICE 不能认定该 SDK 二进制只按 Legacy 分发；清单、商店文案和本记录均改为并列记录两种文本，最终分发口径待按 SDK 来源核实（对照 [LLVM 15.0.4 libcxx LICENSE.TXT](https://raw.githubusercontent.com/llvm/llvm-project/llvmorg-15.0.4/libcxx/LICENSE.TXT)）。

## 5. 功能与资源核对

| 商店文案声明 | 包内证据 | 结论 |
|---|---|---|
| 绘制/编辑原理图，元件库随包分发 | `resources/resfile/share/caneda/libraries/**` 共 188 个条目；ARM64 `libcaneda.so` 含编辑动作字符串 | 一致 |
| 内置 ngspice 仿真 | `libs/<abi>/libngspice.so` 随包；B 的 D17/D18 两套样例均完成仿真与 RAW 核对 | 一致 |
| 波形、网表、仿真日志 | `libcaneda.so` 含 `Simulate`、`View circuit simulation`、`Show circuit netlist` 字符串 | 一致 |
| 「帮助 → 示例电路」两套样例 | `samples/` 下两套 `.xsch`、`expected.json`、`README.md`；`libcaneda.so` 含 `Examples` 字符串 | 一致 |
| 从应用存储打开 / 另存 | `libcaneda.so` 含 `Open from App Storage`、`App &Storage` 字符串 | 一致 |
| 打印 | `module.json` 含 `PRINT` 权限；`libcaneda.so` 含 `Print` 字符串 | 一致 |
| 缺库提示与保存保留（B6） | x86 B6 修复包与 ARM64 Release APP 内嵌 HAP 均含 `Missing symbols`（含 #64）；x86 已在 PC 模拟器复测 | **包内一致；ARM64 运行待复测** |
| 保存失败单次可读提示（C-D4-01） | ARM64 源码提交含 #57；x86 D16 复测通过 | 一致 |

## 6. 样例与资源一致性

- 两套官方样例、`expected.json` 与 `README.md` 均在 x86 团队包、ARM64 预览包与 D18 Release APP 内嵌 HAP 的 `resources/resfile/share/caneda/samples/` 下。
- D18 复测 HAP `010FA1C7…` 与 Release 内嵌 HAP `C33285D9…` 的 348 个同名条目中，除 `ets/modules.abc`（debug/release 编译产物）、`module.json`（`app.debug` false/true、`app.buildMode` release/debug）与 `pack.info`（构建元数据）外逐字节一致；复测 HAP 另含 `ets/sourceMaps.map` 与 `samples/b6-missing-library.xsch` 负例。
- 包内样例在 Windows 构建时为 CRLF；与仓库 Git LF 源文件不是逐字节一致。把 CRLF 归一化为 LF 后，`rc-lowpass.xsch`、`diode-rectifier.xsch`、`expected.json` 的 SHA-256 与 `tests/files/samples/` 完全一致。
- B6 修复包额外包含 `samples/b6-missing-library.xsch` 负例，仅用于 #62 复测；正式 Release APP 不随包下发。

## 7. 材料声明逐项核对与修正

| 材料 | 原表述 | 包内/主线事实 | 处理 |
|---|---|---|---|
| 商店文案 §1 | 包体声明 `tablet` + `2in1` | 仅 x86 Debug 包如此；ARM64 Release APP 仅 `2in1` | 改为分别说明；发布范围以 PC/2in1 为准 |
| 商店文案 §4 | 保存失败提示会重复（C-D4-01） | #57/D16 已修复，失败时只出现一次可读提示 | 从已知限制移除，改为已验证项 |
| 商店文案 §4/§6 | 缺库元件无界面提示（C-D4-02） | #64 已合并；x86 B6 修复包与 ARM64 Release APP 内嵌 HAP 均含 B6，x86 已在 PC 模拟器复测 | 改为已修复 +「ARM64 模拟器运行待复测」 |
| 商店文案 §5 | 18 项权限 | ARM64 Release APP 8 项；x86 Debug 包 18 项 | 权限表改为 ARM64 8 项，并注明 x86 Debug 包差异 |
| 商店文案 §6 | 仅支持 x86_64 | ARM64 Release APP 已存在，成员 B 已在 ARM64 模拟器抽测两套样例与波形 | 改为「ARM64 Release APP + x86_64 模拟器验收」，并限定文件读写在 x86_64 的覆盖范围 |
| 开源清单 §1 | 被测包为 D10 `A2431C30…` | 已被 D17/D18 包取代 | 追加 D18 Release APP/复测 HAP 复核；保留 D10 作为历史 |
| 开源清单 §2 | Qt/Qwt/libc++ 许可证全文未入包；libc++ 记为 Apache-2.0 WITH LLVM-exception | ARM64 Release APP 已带 QtBase/QtSvg/Qwt/SDK NOTICE；NOTICE 同时含 Apache-2.0 WITH LLVM-exception 与 Legacy LLVM License 两种文本 | 更新为「ARM64 已入包；x86 Debug 包未带」；libc++ 两种文本并列记录，最终口径待按 SDK 来源核实 |
| 开源清单 §4 | 许可证全文入包列为待办 | ARM64 Release APP 已完成 | 关闭该项，保留正式 signed 包复核 |

## 8. 仍需组长处理的事项

1. **发布签名与传输已完成，AGC/ARM64 待确认**：D18 重签名 APP `2A92BF9E…` 已通过华为 SDK 外层 APP 验签与 `release` / `app_gallery` Profile 核验，DevEco 日志记录 14:55:05 文件传输成功；AGC 入库、合法性校验与 ARM64 模拟器/设备运行复测仍待完成。
2. **B6 修复在 ARM64 的复测**：Release APP 内嵌 HAP 已含 #64 和 `Missing symbols`；需按 #62 步骤在 ARM64 模拟器复跑缺库提示、保存保留与重开。
3. **发布主体与 vendor 分开记录**：`app.vendor` 按华为 `app.json5` 文档可为可选字段，x86 Debug 包值为 `example` 不代表发布主体；AGC 实际发布主体仍需组长填写并单独记录。
4. **libc++ 分发口径**：SDK NOTICE 同时含 Apache-2.0 WITH LLVM-exception 与 Legacy LLVM License 文本；仅凭 NOTICE 不能认定唯一适用条款，需按 SDK 来源核实最终分发口径。
5. **Qt/Qwt 许可证确认**：Qt 按 LGPLv3 或商业授权的最终选择仍需组长确认；Qt 源码获取方式需写入商店页。
6. **x86_64 包许可证文本**：若 x86_64 HAP 也作为分发物，应补 Qt/Qwt/SDK 许可证文本；若只用于模拟器验收，在交付说明中标注即可。

## 9. 证据与命令

原始输出见 `docs/evidence/c-d18/package-audit.log`。

- 包内清单：`python -m zipfile -l <hap>`；`module.json` 解包后读取 `app`/`module` 字段。
- 权限与 deviceTypes：`module.module.requestPermissions`、`module.module.deviceTypes`。
- 许可证：列出 `resources/resfile/share/caneda/**` 下 `COPYING`/`licenses`。
- 样例：解包后与 `tests/files/samples/` 做 CRLF 归一化比较，输出三个文件一致。
- 二进制特性：在 `libs/*/libcaneda.so` 中检索 `Missing symbols`（D17 ARM64 预览包为 0；D18 Release APP 内嵌 HAP、B6 复测 HAP 与 x86 B6 包均为 1）。

关联记录：[B6 修复与复测](MEMBER_C_D17_B6_MISSING_LIBRARY.md)、[D17 统一候选包样例复跑](MEMBER_C_D17_FINAL_CANDIDATE_SAMPLES.md)、[验收表](MEMBER_C_ACCEPTANCE.md)。
