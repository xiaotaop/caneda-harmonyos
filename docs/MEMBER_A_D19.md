# D19 · 从画原理图到查看波形

演示分两段。先在空白图纸上画一组电阻和电容，展示撤销、重做、连线和重开。再打开带脉冲源、地和瞬态设置的 RC 低通样例，把电阻改为 2 kΩ，用保存后的副本运行仿真。

## 演示前

在 PC 模拟器打开应用，确认左侧元件库已加载。以下用 `1901.xsch` 和 `1902.xsch` 区分两段；如果应用存储已有同名文件，换两个新名字，重开时选本轮保存的文件。取景用 **View → View all**，元件靠近边缘时再点一次 **Zoom out**。

## 第一段 · 画一条连接 R1 和 C1 的导线

1. 从空白原理图开始。点 **Tools → Quick insert…**，输入 `Resistor`，按 Enter，单击画布放置，再按 Esc 结束放置。用相同步骤放置 `Capacitor`，让它在电阻右侧，与电阻同一水平线。
2. 放大到能看清引脚。先点 **Undo**，确认 C1 消失、R1 保留，再点 **Redo** 恢复 C1。确认两个元件都在后，点工具栏 **Wire**，依次单击 R1 右端和 C1 左端的小圆圈，按 Esc。检查内侧两个端点已连成一线，外侧两端仍开路。
3. 选择 **File → Save as to App Storage…**，文件名填 `1901`，保存后核对标签为 `1901.xsch`。点标签的关闭按钮，用 **File → Open from App Storage…** 选中该文件并打开。向观众指出重开后的 R1、C1 和中间的导线。[重开画面](evidence/a-d19/wired-reopened.jpeg) · [现场保存的图纸](evidence/a-d19/1901.xsch)

## 第二段 · 改变 RC 充电速度

1. 在 **Help → Example circuits…** 下拉列表中按名称选择 `rc-lowpass/rc-lowpass.xsch`，点 **OK**。用 **View all** 展示脉冲源 V1、R1、C1 和瞬态设置 Sim1。确认初值为 `R = 1k`、`C = 1u`。
2. 用鼠标双击电阻的锯齿符号，在 **Edit Parameters** 双击 R 行的 Value 单元格。全选后输入 `2k`，按 Enter，再点 **OK**。检查画布显示 `R = 2k`。用 **Save as to App Storage…** 另存为 `1902.xsch`，保留包内原样例。
3. 关闭 `1902.xsch` 标签，从 **Open from App Storage…** 重开该副本。再次核对 R1 为 `2k`、C1 为 `1u`、Sim1 的 `tstop` 为 `7m`。[重开画面](evidence/a-d19/rc-reopened.jpeg) · [仿真输入图纸](evidence/a-d19/1902.xsch)
4. 保持 `1902.xsch` 为当前标签，点工具栏的播放按钮 **Simulate**。看到 **Simulation completed** 后点旁边的 **View circuit simulation**，打开 `result.raw`。如果没出现完成提示，先检查选中的图纸是否含 Sim1，再查看 **Tools → Show simulation log**。[完成提示](evidence/a-d19/rc-completed.jpeg) · [本轮波形](evidence/a-d19/rc-wave.jpeg)
5. 指着图例讲解：红线 `v(in)` 约在 1 ms 从 0 V 跳到 5 V，黄线 `v(out)` 随电容充电逐渐上升。电阻加倍而电容不变，时间常数从 1 ms 增至 2 ms。到 7 ms 时，黄线仍略低于 5 V。需要对照原始 1 kΩ 曲线时可打开 [D17 原样例截图](evidence/a-d17/02-rc-waveform.jpeg)。

## 本轮走查与交接

2026-12-12，成员 A 在 DevEco PC/2in1 模拟器（API 26、x86_64、2560 × 1440）上按上述两段操作，使用 [B6 主修复调试 HAP](MEMBER_A_D18.md)，包名 `com.caneda.desktop`，版本 `1.0.0 (1000000)`，SHA-256 为 `BC457C84A990ADEB90AFECD2D85BA48BE899109240A101F55F04BA9978504076`。HDC 取回的第一份 XML 含两个元件及一根从 (470,280) 到 (800,280) 的导线；第二份含 R1、C1、V1、Sim1 和八根导线，R1 的 R 为 `2k`。波形图来自第二份图纸重开后的同一轮仿真。

D20 在同一调试包复核时发现，连线后点一次 Undo 会移除 C1 并留下导线。第一段已把撤销和重做移到连线前，重走后确认保存重开正常。如果采用 [#68 的「绘波电路」版本](https://github.com/xiaotaop/caneda-harmonyos/pull/68)，需同步核对窗口、关于页和[商店截图](MEMBER_A_D17.md)中的名称与图标。
