# Caneda D13 · 首发资料缺口核对

2026-12-06，北京时间。首发渠道为华为应用市场，目标设备为 **PC/2in1**。本轮核对了仓库资料和 D11 签名演练包；实际发布主体、当前草稿和后台开关留待组长登录 AGC 确认。

## 已核对的依据

- 仓库基线为 `76c4d44e`。商店文案和开源清单已合入主干，保留为初稿。A 的五张截图候选在审核中，B 的仿真证据与候选包复验步骤已归档，C 的 D13 验收汇总在复审流程中。[商店文案](STORE_LISTING_DRAFT.md) · [开源清单](OPEN_SOURCE_NOTICES.md) · [A 的截图候选](https://github.com/xiaotaop/caneda-harmonyos/pull/44) · [B 的仿真复验](MEMBER_B_D12.md) · [C 的验收汇总](https://github.com/xiaotaop/caneda-harmonyos/pull/46)
- D11 演练 APP 的源码为 `8efae371`。本轮复验 APP 和 Profile 签名均通过，包名 `com.caneda.desktop`、版本 `1.0.0`、`versionCode=1000000`。包体声明 `tablet`、`2in1`，AGC 历史登记证据为 PC/2in1。演练停在上传确认页。[D10 发布字段与登记记录](LEADER_D10_WINDOW_RELEASE.md)
- 本轮复核的演练 APP SHA-256 为 `D49BEEBB8A8CC8DDEA2783A5EFEE8FD26B4B79CBD37C646B6AC5D276CAA81ECE`。正式候选包应以 D14 确认的冻结提交为准，并补跑主干上已合入的快速插入焦点修复和仿真中断修复。[#39](https://github.com/xiaotaop/caneda-harmonyos/pull/39) · [#40](https://github.com/xiaotaop/caneda-harmonyos/pull/40)

## 首发材料缺口

| 项目 | D13 核对结果 | 下一步 |
| --- | --- | --- |
| 发布主体和版本 | 包名与已有登记一致，发布主体、当前草稿状态、首发正式版本及分发地区待控制台核对。 | 组长核对 AGC，D16 对正式包重验。 |
| 应用名称和图标 | 历史登记应用名为 Caneda。D11 工程仍沿用 Qt 模板名称和图标，正式图标未定。 | 组长确认名称和图标，候选包同步系统应用列表、窗口／任务栏及商店素材。 |
| 商店介绍及截图 | C 的首发文案初稿已合入。A 的五张截图是调试包候选，最终版需按候选包和商店规格确认。 | A、C 提供最终素材和文案，组长在 D17 终审。 |
| 隐私、权限和能力 | 演练包清单仍有 18 项权限声明，签名预览显示 In-App Purchases。正式权限用途和 AGC 隐私声明、隐私标签、IAP 开关状态待核对。 | 组长核对后台和发布范围，结合最终包确认声明。 |
| 开源材料 | 演练包中找到 Caneda 和 ngspice 的许可文本。Qt、Qwt、libc++ 的许可文本和对应源码／补丁来源待补，Qt 替换或重链接途径待确认。 | C 更新清单并核对候选包，组长确认采用的分发方式。 |
| 资质和备案 | 当前应用草稿实际显示哪些字段，待登录确认。 | 组长记录控制台提示的字段和状态。 |
| 验收覆盖 | 已有模拟器窗口恢复、文件读写和样例仿真证据，来自不同调试包。C 的 D13 汇总正在复审。 | D14 冻结时确认缺陷负责人，D15 在同一候选包复测。 |

截图规格按 PC/2in1 检查。当前华为文件要求列出应用介绍图为 1920×1280，3–10 张，单张最多 5 MB，格式为 JPG、JPEG 或 PNG。图标为 PNG，216×216 或 1024×1024，最多 3 MB。填写时再核对应用页面提示。[华为应用文件要求](https://developer.huawei.com/consumer/cn/doc/app/agc-help-connect-api-appendix-requirement-0000002271160693/)

## AGC 手动核对

1. 用原开发者账号进入 **应用管理 → Caneda**，选中已有应用。记录实际发布主体与团队、`com.caneda.desktop`、**PC/2in1**、当前版本状态。
2. 打开 **应用上架 → 应用信息**。如从应用列表进入，可先点击 **分发**。查看现有草稿的地区、分类、图标、介绍和截图，逐项记为「已填」「缺失」或「无法确认」。
3. 查看 **隐私声明／隐私标签**及页面提示的资质或备案项。若 **开放能力管理** 可见，查看 **应用内购买服务**一行的现有状态。核对完成后退出页面即可。

[华为支持设备配置](https://developer.huawei.com/consumer/cn/doc/app/agc-help-release-app-devicetype-0000002271592112/) · [华为应用上架流程](https://developer.huawei.com/consumer/cn/doc/app/agc-help-release-app-guide-0000002287176372/) · [华为应用内购买能力入口](https://developer.huawei.com/consumer/cn/doc/App/switch-0000001958955097/)
