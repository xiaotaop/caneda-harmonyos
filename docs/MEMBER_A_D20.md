# D20 · 演示流程复核

2026-12-13，成员 A 在 DevEco PC 模拟器（API 26、x86_64、2560 × 1440）复核了[两段演示](https://github.com/xiaotaop/caneda-harmonyos/blob/994f845707c5b78b9ba65daadef738ca413cb672/docs/MEMBER_A_D19.md)。使用 [B6 主修复调试包](MEMBER_A_D18.md) `com.caneda.desktop` 1.0.0 (1000000)，对应 HAP 的 SHA-256 为 `BC457C84A990ADEB90AFECD2D85BA48BE899109240A101F55F04BA9978504076`。

**演示时先撤销和恢复 C1，再连线。** 两段流程在此包上均可走通。下面的文件名是本轮实际使用的副本，现场重演时请换用空闲文件名。

## 画图与重开

- 原顺序有风险。放好 R1、C1，用 Wire 连接内侧引脚，按 Esc 后点一次 Undo，[C1 消失，导线仍在](evidence/a-d20/undo.jpeg)。Redo 恢复 C1 后，另存并重开 `2001.xsch`，两个元件和连线都在。
- 另建空白图复测。放好两个元件后先点 [Undo](evidence/a-d20/before-wire-undo.jpeg)，确认只剩 R1，再点 [Redo](evidence/a-d20/before-wire-redo.jpeg) 恢复 C1。此时再连线，另存到应用存储，关闭标签并[重开](evidence/a-d20/corrected-reopened.jpeg)。[2003.xsch](evidence/a-d20/2003.xsch) 含 R1、C1 和一根从 (470,280) 到 (800,280) 的导线。
- [#69](https://github.com/xiaotaop/caneda-harmonyos/pull/69) 已调整演示顺序。应用的连线撤销行为仍需留意，现场请避免把 Undo 讲成撤销导线。

## RC 样例与波形

1. 在 Help → Example circuits 中按名称选 `rc-lowpass/rc-lowpass.xsch`。双击 R1，将 R 从 `1k` 改为 `2k`，按 Enter 并点 OK，另存为 [2002.xsch](evidence/a-d20/2002.xsch)。
2. 关闭后从应用存储重开，核对 R 为 `2k`、C 为 `1u`、Sim1 的 tstop 为 `7m`。保持该副本为当前标签，点击 Simulate，看到 [Simulation completed](evidence/a-d20/rc-completed.jpeg)。
3. 点击 View circuit simulation 打开[本轮波形](evidence/a-d20/rc-wave.jpeg)。按图读数，红线约在 1 ms 升至 5 V，黄线在 3 ms 约为 3.2 V、7 ms 约为 4.75 V，与 2 ms 时间常数相符。此处仅复核演示读图。

## 更换演示包时

当前窗口名为 Caneda，[关于页](evidence/a-d20/about.jpeg) 显示 Caneda 0.4.0，顶部菜单为黑底深色字。尚未拿到 [#68](https://github.com/xiaotaop/caneda-harmonyos/pull/68) 的 x86_64 调试包。若采用「绘波电路」1000001，需核对包号和摘要，检查图标、窗口标题、关于页和菜单可读性，复测最终交互改动，并按[原取景](MEMBER_A_D17.md)重拍四张商店图。本页截图仅记录旧调试包的测试结果。
