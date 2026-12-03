# Caneda D10 · 窗口恢复与发布字段核对

日期：2026-12-03，模拟器 Harmony PC Test，HarmonyOS 7.0.0.107 SP8、API 26、x86_64、2in1。

## 包与测试记录

- 源码提交 `8efae3713586ae1169ad26698448f51d0f00450e`，调试 HAP `com.caneda.desktop`，版本 `1.0.0 (1000000)`。
- HAP 41,385,436 字节，SHA-256 `3BF95CC3561F8AC1F87092AEBC81444554507FCAE0D771E966CA66285EEEAB69`。[包体核对](evidence/leader-d10/hap-metadata.log)
- Stage 测试 2 项通过，Hvigor 34 项任务完成，模拟器覆盖安装并启动。[测试日志](evidence/leader-d10/stage-tests.log) · [构建与安装记录](evidence/leader-d10/build-and-install.log)

| 组长手测项 | 结果 |
| --- | --- |
| 最小化后从模拟器任务栏恢复 | 组长确认正常 |
| 最大化后还原 | 组长确认正常 |
| 正常退出并重新启动后恢复窗口布局 | 组长确认正常 |

[组长提供的 RC 窗口截图](evidence/leader-d10/04-user-rc-window.png)记录应用打开 RC 样例时的状态。三项窗口操作结果来自组长的手测反馈。

## 发布字段

| 字段 | 本轮核对结果 |
| --- | --- |
| 应用名与包名 | 此前 AGC 登记截图为 `Caneda`、`com.caneda.desktop`。包名与 HAP 一致。工程 AppScope 显示名仍为 `ohosQtTemplate`，Ability 名称资源仍为 `label`，发布版本待统一。 |
| 设备类型 | AGC 登记截图为 PC/2in1。调试包声明 `tablet` 和 `2in1`。发布包按正式设备范围核对。 |
| 图标 | 未定稿。生成工程的 `app_icon.png`、Ability 分层图标及启动图标与 Qt Stage 模板逐文件哈希相同。可考虑采用[上游桌面图标](../images/icons/caneda.png)。 |
| 版本与签名 | 当前包为 `1.0.0 (1000000)` 未签名调试 HAP。正式版本号与 Release APP 签名留待发布准备。 |
| 权限与素材 | 当前包声明 18 项权限，待按实际功能收敛并核对用途。商店介绍、截图、隐私声明与隐私标签的当前填写状态待在 AGC 确认。 |

[华为发布应用说明](https://developer.huawei.com/consumer/cn/doc/harmonyos-guides/ide-publish-app/) · [按设备类型上架说明](https://developer.huawei.com/consumer/cn/doc/App/agc-help-release-harmonyos-app-apps-by-device-type-0000002694690056/)
