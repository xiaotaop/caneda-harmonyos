# 第三方开源组件与许可证清单（初稿）

- 日期：2026-12-05（D12 起草），2026-12-11（D18 按 ARM64 Release APP 复核）
- 分支：`feature/c-d12-store-materials`
- 范围：Caneda 鸿蒙 PC 首发版 HAP（`com.caneda.desktop`）随包分发的全部二进制与资源
- 状态：**D18（2026-12-11）复核候选包**。本清单只登记已核实的组件、版本与许可证；未核实项标注在 §5。

## 1. 清点方法

1. **入包内容**：从被测 HAP 解包列出 `libs/<abi>/*.so` 与 `resources/resfile/**`，作为清单的唯一依据（不以源码树推断）。
2. **版本**：从二进制内的版本字符串或源码头文件读取，不凭记忆填写。
3. **许可证**：读取各组件源码树内随附的许可证文件原文首段；Qt 组件按源码内 `SPDX-License-Identifier` 标注记录。
4. **随包许可证文件**：确认 HAP 内是否已包含对应许可证全文。

D18 复核以组长 D18 ARM64 未签名 Release APP `caneda-1.0.0-arm64-v8a-d18-unsigned.app`（16,782,837 字节，SHA-256 `B4174E564B446D5F2DEA16AE491CAE8F94E8AA89906D177BD96773F6CDE78188`；内嵌 HAP 41,364,043 字节，SHA-256 `C33285D92E9D2F3986683BA188306B4C10DDAA32BE236BE0E07801C59375451E`，`release`/`debug=false`、`2in1`、8 项权限、含 #64）为主；并用 ARM64 B6 复测 HAP `010FA1C7…`（41,402,876 字节）核对库与资源。另对照 D17 ARM64 预览包 `41330701…`、x86_64 团队候选 `27BFA52E…` 与 C 的 B6 修复包 `BC457C84…`。D10 调试包 `A2431C30…` 的旧记录保留为历史依据。D18 重签名 APP 为 `2A92BF9E7B23F8C99472EDF68C3EF3C5449BAE18D47B45AE4D3633497EB3BBC6`（构建号 1），已通过华为 SDK 外层验签与 Profile 核验；其包内清单以未签名基线 `B4174E56…` 为准，签名前后载荷条目一致。

## 2. 随包二进制组件

| 组件 | 版本 | 入包文件 | 许可证 | 许可证原文是否随包 |
|---|---|---|---|---|
| Caneda | 0.4.0（本仓库） | `libs/<abi>/libcaneda.so` | GPL-2.0（仓库 `COPYING`） | 是：ARM64 `COPYING`（18,341 字节）；x86 B6 包为 18,001 字节 |
| ngspice | 47 | `libs/<abi>/libngspice.so` | Modified BSD 为主，混合 LGPLv2 / MIT / MPLv2.0 / public domain（详见 `NGSPICE-COPYING`） | 是：`NGSPICE-COPYING`（45,714 字节，两架构均有） |
| Qt 5（QtBase） | 5.15.16 | `libQt5Core.so`、`libQt5Gui.so`、`libQt5Widgets.so`、`libQt5Network.so`、`libQt5Concurrent.so`、`libQt5OpenGL.so`、`libQt5PrintSupport.so` | LGPL-3.0-only（源码头 `SPDX-License-Identifier: … OR LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only`，本次按 LGPLv3 分发） | ARM64 是：`QtBase-LGPL-3.0.txt`（8,173）/ `QtBase-GPL-3.0.txt`（35,147）；x86 调试包否 |
| Qt 5 SVG | 5.15.16 | `libQt5Svg.so`、`plugins/imageformats/libqsvg.so`、`plugins/iconengines/libqsvgicon.so` | LGPL-3.0-only | ARM64 是：`QtSvg-LGPL-3.0.txt`（8,174）/ `QtSvg-GPL-3.0.txt`（35,147）；x86 调试包否 |
| Qt for HarmonyOS 平台插件 | 5.15.16（`qtbase/src/plugins/platforms/ohos`） | `libqohos.so` | LGPL-3.0-only（源码头 `SPDX-License-Identifier: LicenseRef-Qt-Commercial OR LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only`） | 由 ARM64 包内 QtBase LGPLv3 文本覆盖；x86 调试包否 |
| Qwt | 6.1.6 | `libqwt.so` | Qwt License 1.0（LGPL + 两项例外，见 §3） | ARM64 是：`Qwt-6.1.6-COPYING.txt`（27,946）；x86 调试包否 |
| LLVM libc++ 运行时 | 随 DevEco Native SDK 26.0.0.105 | `libc++_shared.so` | 包内 `HarmonyOS-Native-SDK-NOTICE.txt` 同时含 Apache-2.0 WITH LLVM-exception 与 Legacy LLVM License（UIUC/NCSA BSD-like 或 MIT）两种文本；最终分发口径待按 SDK 来源核实 | ARM64 是：`HarmonyOS-Native-SDK-NOTICE.txt`（1,251,589，含 libc++/libc++abi notices）；x86 调试包否 |

Qt 与 Qwt 的二进制均以独立 `.so` 入包，未对 Qt/Qwt 做修改。D18 ARM64 Release APP 已带 QtBase/QtSvg LGPLv3/GPLv3、Qwt License 与 Native SDK NOTICE；x86_64 调试包未带这些文本，不作为上架包。签名发布包中「用户可用自行修改的 Qt 库替换本包所带库」这一 LGPLv3 要求是否成立，**尚待核实**（见 §3.4 与 §4）。

## 3. 需要注意的许可证条款

### 3.1 Caneda 本体：GPL-2.0

`COPYING` 为 GNU GPL v2。首发版以 GPL-2.0 分发，需在商店页与包内保留许可证全文与版权声明；源码应按 GPL 要求可获取（本仓库即为源码）。

### 3.2 ngspice：混合许可证

`NGSPICE-COPYING` 明确：ngspice 主体为 Modified BSD，但以下子目录为其他许可证——

- `src/tclspice.c`：LGPLv2
- `src/maths/sparse`：MIT（兼容 New BSD）
- `src/maths/KLU`：LGPLv2
- `src/osdi`：MPLv2.0
- `src/spicelib/devices/ndev`、`src/xspice`：public domain（其中 `src/xspice/icm/table` 为 GPLv2 or newer）
- `src/frontend/numparam`：LGPLv2 or newer
- 手册：CC-BY-SA v4.0

本次构建已关闭 XSPICE、OSDI（`--disable-xspice --disable-osdi`），因此入包的 `libngspice.so` 不含 xspice 与 osdi 代码；但 **KLU（LGPLv2）与 numparam（LGPLv2 or newer）仍在库内**，LGPLv2 条款适用于这两个子模块。

### 3.3 Qwt：LGPL + 例外

Qwt License 1.0 在 LGPL 之上加了两项例外（原文见 `qwt-6.1.6/COPYING`）：

1. 继承自 Qwt 控件的子类不构成衍生作品；
2. 静态链接应用不构成衍生作品，也不要求提供应用源码。

本包为动态链接，两项例外均未触发；未修改 Qwt。

### 3.4 Qt：LGPLv3 条款与待核实的替换途径

拟采用 **LGPL-3.0-only** 分发 Qt（源码头 `SPDX-License-Identifier: LicenseRef-Qt-Commercial OR LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only`）。该选择尚需组长确认；若改用商业授权，本节需相应改写。

LGPLv3 的两项要求与当前状态：

| 要求 | 当前状态 | 结论 |
|---|---|---|
| 随分发附带许可证全文 | D18 ARM64 Release APP 已带 QtBase/QtSvg LGPLv3+GPLv3、Qwt COPYING 与 HarmonyOS Native SDK NOTICE（含 libc++）；x86 调试包未带 | **ARM64 已满足**；发布签名后复核 |
| 允许用户用自行修改的 Qt 库替换本包所带库 | 入包形式为独立 `.so`，但签名发布包中「替换 → 重打包 → 正常运行」的途径未验证 | **待核实**，不写作已满足 |

「动态链接即满足 LGPLv3 库替换要求」这一结论**本轮不成立**：独立 `.so` 只能证明当前的链接与打包方式，不能证明签名发布包在替换修改版 Qt 后仍可重打包与运行。参考 [Qt 开源许可说明](https://www.qt.io/faq/qt-open-source-licensing)。

拟采用与待验证的途径（候选包阶段执行）：

1. **许可证入包**：D18 ARM64 Release APP 已包含 `QtBase-LGPL-3.0.txt`、`QtBase-GPL-3.0.txt`、`QtSvg-LGPL-3.0.txt`、`QtSvg-GPL-3.0.txt`、`Qwt-6.1.6-COPYING.txt`、`HarmonyOS-Native-SDK-NOTICE.txt`（含 libc++），位于 `resfile/share/caneda/licenses/`；x86 调试包仍未带。
2. **源码获取**：在商店页注明 Qt 5.15.16 源码地址、本项目所用补丁，以及 Qwt 6.1.6 与 ngspice 47 的源码来源。
3. **替换途径验证**：以一份自行修改的 Qt 库（例如仅改动版本字符串或任意一处）替换包内同名 `.so`，重新打包并在模拟器上启动，确认应用正常运行且仍可仿真——用来证明替换途径可行。
4. **未修改声明**：确认入包的 Qt / Qwt 与上游构建逐字节一致（当前仅确认未改源码，未做二进制比对）。

## 4. 待办与缺口

| 缺口 | 说明 | 建议负责人 |
|---|---|---|
| ~~Qt / Qwt / libc++ 许可证全文未入包~~ | ARM64 Release APP 已补齐；x86 调试包未带（不作为上架包）。正式签名包出包后复核 | 成员 C（D18 已核） |
| Qt 源码获取方式 | LGPLv3 要求提供或指明源码获取途径；需在商店页注明 Qt 5.15.16 源码地址与本项目所用补丁 | 组长 / 发布材料 |
| **库替换途径未验证** | 用修改版 Qt 库替换包内 `.so` 后能否重打包并正常运行，尚未验证；见 §3.4 第 3 项 | 成员 C，候选包阶段 |
| **Qt 拟用许可证待确认** | 本清单按 LGPL-3.0-only 记录；若改商业授权需改写 §2/§3.4 | 组长 |
| 是否启用 Qt 商业许可 | 若后续改用商业授权，本清单中 Qt 各项的许可证需相应改写 | 组长 |
| ngspice 商标与署名 | Modified BSD 要求保留版权声明，已随包；是否需要额外署名段落待定 | 组长 |
| 正式包复核 | 正式签名包出包后需重新解包核对本清单（尤其 `libngspice.so` 是否仍为关闭 XSPICE/OSDI 的构建） | 成员 C |
| **包体复核来源** | D18 以 ARM64 Release APP `B4174E56…`/内嵌 HAP `C33285D9…` 为主、B6 复测 HAP `010FA1C7…`、D17 ARM64 预览包 `41330701…`、x86 团队候选 `27BFA52E…` 与 B6 修复包 `BC457C84…` 对照；D10 `A2431C30…` 与 D11 签名演练包保留为历史依据 | 成员 C（D18 已核） |
| **AGC 入库与合法性校验待确认** | D18 重签名 APP `2A92BF9E…` 已通过华为 SDK 外层 APP 验签与 `release` / `app_gallery` Profile 核验，签名前后 344 个条目逐字节一致，DevEco 日志 14:55:05 记录传输成功；未签名 APP `B4174E56…` 保留为取证基线。AGC 入库、合法性校验与 ARM64 运行待完成 | 组长 |
| **ARM64 的 B6 复核** | D18 Release APP 内嵌 HAP 已含 #64 与 `Missing symbols`；需按 #62 在 ARM64 模拟器复跑运行路径 | 成员 C / 成员 A |
| **libc++ 分发口径** | SDK NOTICE 同时含 Apache-2.0 WITH LLVM-exception 与 Legacy LLVM License；仅凭 NOTICE 不能认定唯一条款，需按 SDK 来源核实 | 组长 / 成员 C |
| x86_64 包许可证文本 | 若 x86 HAP 也作为分发物，需补 Qt/Qwt/SDK 许可证文本；仅模拟器验收则在交付说明中标注 | 组长 |

## 5. 未核实项

- **Qt 内部第三方库**：`qtbase/src/3rdparty` 下随 Qt 一起编译进 `libQt5Core.so` / `libQt5Gui.so` 的组件（ohos-libpng、ohos-libjpeg、ohos-fontconfig、harfbuzz-ng、double-conversion、libexpat、md4c、ohos-openssl 等）在 Qt 的 LGPL 分发中通常由 Qt 侧统一声明，本清单未逐个展开。若审核要求逐项列出，需要从 Qt 源码树的 `src/3rdparty/*/LICENSE*` 汇总。
- **OpenSSL**：`qtbase/src/3rdparty/ohos-openssl` 只有头文件（`OPENSSL_VERSION_TEXT "OpenSSL 3.0.7 1 Nov 2022"`），不随包分发库；Qt Network 是否在运行时链接系统 OpenSSL 未核实。
- **设备侧字体与系统库**：应用运行依赖系统提供的 musl `libc.so` 与 HarmonyOS 框架库，不属随包分发内容，未列入。

## 6. 相关文件

| 文件 | 用途 |
|---|---|
| `docs/OPEN_SOURCE_NOTICES.md` | 本清单 |
| `docs/STORE_LISTING_DRAFT.md` | 商店文案初稿（含许可证摘要与权限说明） |
| `docs/MEMBER_C_D18_MATERIAL_PACKAGE_AUDIT.md` | D18 材料与包内功能一致性复核 |
| `docs/MEMBER_C_D12_STORE_MATERIALS.md` | D12 记录 |
| `resources/resfile/share/caneda/COPYING` | 包内 GPL-2.0 全文 |
| `resources/resfile/share/caneda/NGSPICE-COPYING` | 包内 ngspice 许可证全文 |
