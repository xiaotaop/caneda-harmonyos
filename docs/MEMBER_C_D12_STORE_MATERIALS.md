# 成员 C · D12 商店文案与开源清单初稿

- 日期：2026-12-05
- 分支：`feature/c-d12-store-materials`
- 计划项：D12「起草商店文案与开源清单」
- 结论：**初稿已产出，待组长复核**。两份材料：`docs/STORE_LISTING_DRAFT.md`、`docs/OPEN_SOURCE_NOTICES.md`。本轮只做文档起草与清点，未改代码、未改打包脚本、未重新构建。

## 1. 产出

| 文件 | 内容 | 状态 |
|---|---|---|
| `docs/OPEN_SOURCE_NOTICES.md` | 随包第三方组件、版本、许可证与待办缺口 | 初稿 |
| `docs/STORE_LISTING_DRAFT.md` | 应用信息、描述、已验证功能、权限说明、已知限制、许可证摘要、截图候选 | 初稿 |

## 2. 开源清单的清点依据

清单里的每一项都从被测 HAP 解包核对，不是从源码树推断：

- **入包二进制**：`libs/x86_64/` 下 15 个 `.so`（`libcaneda.so`、`libngspice.so`、`libQt5{Core,Gui,Widgets,Network,Concurrent,OpenGL,PrintSupport,Svg}.so`、`libqohos.so`、`libqwt.so`、`libqsvg.so`、`libqsvgicon.so`、`libc++_shared.so`）。
- **随包许可证文件**：只有 `resources/resfile/share/caneda/COPYING`（GPL-2.0，18,001 字节）与 `NGSPICE-COPYING`（45,714 字节）。
- **版本来源**：Qt 由二进制内字符串确认（`Qt 5.15.16 (x86_64-little_endian-lp64 shared (dynamic) release build; by Clang 15.0.4)`）；Qwt 由 `qwt_global.h` 的 `QWT_VERSION_STR "6.1.6"` 确认；ngspice 由 `NGSPICE-COPYING` 与运行日志 `ngspice-47 shared library` 确认；libc++ 随 DevEco Native SDK 26.0.0.105。
- **许可证来源**：读取各组件源码树内随附的许可证文件首段；Qt 组件按源码头 `SPDX-License-Identifier` 记录。

被测包取 D10 调试包 `caneda-d10-testcases.hap`（SHA-256 `A2431C30…`，源码 `29f3a426`），因为它是当前唯一同时包含仿真后端与负例资源的包；正式签名包出包后需重新核对。

## 3. 清点中确认的三件事

1. **ngspice 是混合许可证**，不是单一 BSD。`NGSPICE-COPYING` 列出 `src/maths/KLU`（LGPLv2）、`src/frontend/numparam`（LGPLv2 or newer）、`src/osdi`（MPLv2.0）、`src/xspice`（public domain，其中 `icm/table` 为 GPLv2+）等。本轮构建用 `--disable-xspice --disable-osdi`，因此入包库不含 xspice 与 osdi，但 **KLU 与 numparam 仍在库内**，LGPLv2 条款适用于这两个子模块。这一点清单里单独写明了。
2. **Qt / Qwt / libc++ 的许可证全文没有入包**。LGPLv3 与 Apache-2.0 都要求随分发附带许可证文本，这是当前最大的缺口，已列入 §4 待办并建议由 C 修改 `build_caneda_hap.ps1` 补入 `resfile/share/caneda/licenses/`。同时「动态链接即满足 LGPLv3 库替换要求」**本轮不作结论**：独立 `.so` 只说明当前链接与打包方式，签名包中替换修改版 Qt 后能否重打包并运行仍待候选包阶段验证（清单 §3.4 已列出拟采用与待验证的四项途径）。
3. **权限来自 Qt Stage 模板默认值**，共 18 项，其中只有文件读写、打印、网络兜底、退出前保存与本应用功能相关；相机、麦克风、定位、蓝牙、陀螺仪等 13 项均不依赖。文案里逐项列出并建议提审前裁剪，本轮未改动模板。

## 4. 结论边界

- **未验证项已标注**：Qt 内部随 `libQt5Core/Gui` 一起编译的第三方库（ohos-libpng、ohos-libjpeg、ohos-fontconfig、harfbuzz-ng、double-conversion、libexpat、md4c 等）在 Qt 的 LGPL 分发中通常由 Qt 侧统一声明，本清单未逐项展开；若审核要求逐项列出，需从 `qtbase/src/3rdparty/*/LICENSE*` 汇总。
- **OpenSSL 未随包分发**：`qtbase/src/3rdparty/ohos-openssl` 只有头文件（`OpenSSL 3.0.7 1 Nov 2022`），Qt Network 运行时是否链接系统 OpenSSL 未核实。
- **商店文案的功能声明**只写了验收表里已留证的行为；未验证或存在限制的项目放在「已知限制」，不进卖点。整流纹波、C-D4-01、C-D4-02、真机验证、x86_64 限制都如实列出。
- **本轮不涉及**截图整理（成员 A 负责）与仿真日志说明（成员 B 负责）；文案里只列了可复用的现有证据截图作为候选。
- **正式包复核**：签名包出包后需重新解包核对清单，尤其确认 `libngspice.so` 仍是关闭 XSPICE/OSDI 的构建。本轮清点基于 C 自建的 D10 调试包 `A2431C30…`；组长另行用 D11 签名演练 APP 复核（解包后同样只发现 Caneda 与 ngspice 的许可文本），该签名演练包未经 C 独立复核，两者一致性待候选包阶段确认。
- **Qt 拟用许可证待确认**：清单按 LGPL-3.0-only 记录，若改用商业授权需改写 §2/§3.4。

## 5. 本次归档

| 文件 | 用途 |
|---|---|
| `docs/MEMBER_C_D12_STORE_MATERIALS.md` | 本记录 |
| `docs/OPEN_SOURCE_NOTICES.md` | 开源清单与许可证条款 |
| `docs/STORE_LISTING_DRAFT.md` | 商店文案初稿 |
