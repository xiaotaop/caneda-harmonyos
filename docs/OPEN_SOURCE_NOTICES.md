# 第三方开源组件与许可证清单（初稿）

- 日期：2026-12-05（D12 起草）
- 分支：`feature/c-d12-store-materials`
- 范围：Caneda 鸿蒙 PC 首发版 HAP（`com.caneda.desktop`）随包分发的全部二进制与资源
- 状态：**D16（2026-12-09）提交组长复核**。本清单只登记已核实的组件、版本与许可证；未核实项标注在 §5。

## 1. 清点方法

1. **入包内容**：从被测 HAP 解包列出 `libs/x86_64/*.so` 与 `resources/resfile/**`，作为清单的唯一依据（不以源码树推断）。
2. **版本**：从二进制内的版本字符串或源码头文件读取，不凭记忆填写。
3. **许可证**：读取各组件源码树内随附的许可证文件原文首段；Qt 组件按源码内 `SPDX-License-Identifier` 标注记录。
4. **随包许可证文件**：确认 HAP 内是否已包含对应许可证全文。

被测包取 D10 调试包 `caneda-d10-testcases.hap`（41,483,746 字节，SHA-256 `A2431C30…`，源码提交 `29f3a426`）。它是当前唯一包含完整仿真后端与负例资源的包，包内二进制与首发版预期一致；正式签名包出包后需重新核对一遍。

## 2. 随包二进制组件

| 组件 | 版本 | 入包文件 | 许可证 | 许可证原文是否随包 |
|---|---|---|---|---|
| Caneda | 0.4.0（本仓库） | `libs/x86_64/libcaneda.so` | GPL-2.0（仓库 `COPYING`） | 是：`resources/resfile/share/caneda/COPYING`（18,001 字节） |
| ngspice | 47 | `libs/x86_64/libngspice.so` | Modified BSD 为主，混合 LGPLv2 / MIT / MPLv2.0 / public domain（详见 `NGSPICE-COPYING`） | 是：`resources/resfile/share/caneda/NGSPICE-COPYING`（45,714 字节） |
| Qt 5（QtBase） | 5.15.16 | `libQt5Core.so`、`libQt5Gui.so`、`libQt5Widgets.so`、`libQt5Network.so`、`libQt5Concurrent.so`、`libQt5OpenGL.so`、`libQt5PrintSupport.so` | LGPL-3.0-only（源码头 `SPDX-License-Identifier: … OR LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only`，本次按 LGPLv3 分发） | **否**（见 §4 待办） |
| Qt 5 SVG | 5.15.16 | `libQt5Svg.so`、`plugins/imageformats/libqsvg.so`、`plugins/iconengines/libqsvgicon.so` | LGPL-3.0-only | **否** |
| Qt for HarmonyOS 平台插件 | 5.15.16（`qtbase/src/plugins/platforms/ohos`） | `libqohos.so` | LGPL-3.0-only（源码头 `SPDX-License-Identifier: LicenseRef-Qt-Commercial OR LGPL-3.0-only OR GPL-2.0-only OR GPL-3.0-only`） | **否** |
| Qwt | 6.1.6 | `libqwt.so` | Qwt License 1.0（LGPL + 两项例外，见 §3） | **否** |
| LLVM libc++ 运行时 | 随 DevEco Native SDK 26.0.0.105 | `libc++_shared.so` | Apache-2.0 WITH LLVM-exception | **否** |

Qt 与 Qwt 的二进制均以独立 `.so` 入包，未对 Qt/Qwt 做修改。这只说明**当前的链接与打包方式**；签名发布包中「用户可用自行修改的 Qt 库替换本包所带库」这一 LGPLv3 要求是否成立，**尚待核实**（见 §3.4 与 §4）。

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
| 随分发附带许可证全文 | 包内**没有** Qt / Qwt / libc++ 的许可证文本 | **未满足**，候选包待办（§4） |
| 允许用户用自行修改的 Qt 库替换本包所带库 | 入包形式为独立 `.so`，但签名发布包中「替换 → 重打包 → 正常运行」的途径未验证 | **待核实**，不写作已满足 |

「动态链接即满足 LGPLv3 库替换要求」这一结论**本轮不成立**：独立 `.so` 只能证明当前的链接与打包方式，不能证明签名发布包在替换修改版 Qt 后仍可重打包与运行。参考 [Qt 开源许可说明](https://www.qt.io/faq/qt-open-source-licensing)。

拟采用与待验证的途径（候选包阶段执行）：

1. **许可证入包**：把 Qt 源码树的 `LICENSE.LGPLv3`、`qwt/COPYING`、LLVM `LICENSE.TXT` 放入 `resfile/share/caneda/licenses/`，并在商店页与包内注明。
2. **源码获取**：在商店页注明 Qt 5.15.16 源码地址、本项目所用补丁，以及 Qwt 6.1.6 与 ngspice 47 的源码来源。
3. **替换途径验证**：以一份自行修改的 Qt 库（例如仅改动版本字符串或任意一处）替换包内同名 `.so`，重新打包并在模拟器上启动，确认应用正常运行且仍可仿真——用来证明替换途径可行。
4. **未修改声明**：确认入包的 Qt / Qwt 与上游构建逐字节一致（当前仅确认未改源码，未做二进制比对）。

## 4. 待办与缺口

| 缺口 | 说明 | 建议负责人 |
|---|---|---|
| Qt / Qwt / libc++ 许可证全文未入包 | LGPLv3 与 Apache-2.0 均要求随分发附带许可证文本；建议把 `LICENSE.LGPLv3`、`qwt/COPYING`、LLVM `LICENSE.TXT` 放入 `resfile/share/caneda/licenses/` | 成员 C（需改 `build_caneda_hap.ps1`），候选包阶段 |
| Qt 源码获取方式 | LGPLv3 要求提供或指明源码获取途径；需在商店页注明 Qt 5.15.16 源码地址与本项目所用补丁 | 组长 / 发布材料 |
| **库替换途径未验证** | 用修改版 Qt 库替换包内 `.so` 后能否重打包并正常运行，尚未验证；见 §3.4 第 3 项 | 成员 C，候选包阶段 |
| **Qt 拟用许可证待确认** | 本清单按 LGPL-3.0-only 记录；若改商业授权需改写 §2/§3.4 | 组长 |
| 是否启用 Qt 商业许可 | 若后续改用商业授权，本清单中 Qt 各项的许可证需相应改写 | 组长 |
| ngspice 商标与署名 | Modified BSD 要求保留版权声明，已随包；是否需要额外署名段落待定 | 组长 |
| 正式包复核 | 正式签名包出包后需重新解包核对本清单（尤其 `libngspice.so` 是否仍为关闭 XSPICE/OSDI 的构建） | 成员 C |
| **包体复核来源** | 本轮清点基于 C 自建的 D10 调试包 `A2431C30…`；组长另行用 D11 签名演练 APP 复核，解包后同样只发现 Caneda 与 ngspice 的许可文本。该签名演练包**未经 C 独立复核**，两者一致性待候选包阶段确认 | 成员 C / 组长 |

## 5. 未核实项

- **Qt 内部第三方库**：`qtbase/src/3rdparty` 下随 Qt 一起编译进 `libQt5Core.so` / `libQt5Gui.so` 的组件（ohos-libpng、ohos-libjpeg、ohos-fontconfig、harfbuzz-ng、double-conversion、libexpat、md4c、ohos-openssl 等）在 Qt 的 LGPL 分发中通常由 Qt 侧统一声明，本清单未逐个展开。若审核要求逐项列出，需要从 Qt 源码树的 `src/3rdparty/*/LICENSE*` 汇总。
- **OpenSSL**：`qtbase/src/3rdparty/ohos-openssl` 只有头文件（`OPENSSL_VERSION_TEXT "OpenSSL 3.0.7 1 Nov 2022"`），不随包分发库；Qt Network 是否在运行时链接系统 OpenSSL 未核实。
- **设备侧字体与系统库**：应用运行依赖系统提供的 musl `libc.so` 与 HarmonyOS 框架库，不属随包分发内容，未列入。

## 6. 相关文件

| 文件 | 用途 |
|---|---|
| `docs/OPEN_SOURCE_NOTICES.md` | 本清单 |
| `docs/STORE_LISTING_DRAFT.md` | 商店文案初稿（含许可证摘要与权限说明） |
| `docs/MEMBER_C_D12_STORE_MATERIALS.md` | D12 记录 |
| `resources/resfile/share/caneda/COPYING` | 包内 GPL-2.0 全文 |
| `resources/resfile/share/caneda/NGSPICE-COPYING` | 包内 ngspice 许可证全文 |
