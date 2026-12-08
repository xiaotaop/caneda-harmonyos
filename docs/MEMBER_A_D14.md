# D14 · 冻结提交的原理图交互回归

2026-12-07，成员 A 从 `release/harmony-first` 的冻结提交 `c1f8217c05e5e6fc35f7a9672a7cda219cdb7f1b` 重新构建并安装 Caneda 0.4.0，在 Ubuntu 24.04.4（WSL）、Qt 5.15.13、libngspice 42 上运行仓库已有的六组探针。前五项使用 X11 窗口（Qt xcb），最后一项使用 Qt offscreen。六组均以 0 退出。[构建哈希、探针输出与网表摘录](evidence/a-d14/regression.txt)

| 操作 | 本次观察 |
| --- | --- |
| [元件搜索与焦点](../tests/schematic/d3/probe.cpp) | 搜索 capacitor，用 ↓ 和 Enter 选中 Capacitor，在 (40,30) 放置并按 Esc。焦点回到画布；点击搜索框后，Ctrl+A 可替换为 resistor。 |
| [空白图放置、连线、保存](../tests/schematic/d4/probe.cpp) | 放置 R1、C1 后连接内侧引脚。两端在运行时双向连通，两个外侧引脚保持开路。Ctrl+S 后独立解析 XML，确认两个元件与一根导线的实际坐标。 |
| [重开、跨窗口尺寸撤销与重做](../tests/schematic/d9/probe.cpp) | 重新打开上一步保存的图纸副本，删除 R1，将窗口由 900×620 调为 1200×780 后撤销，再重做，恢复原窗口尺寸后再次撤销。五步元件数依次为 2、1、2、1、2；撤销后 R1 可在原位点中，两个内侧引脚恢复连接。 |
| [画布菜单缩放](../tests/schematic/d7/probe.cpp) | 打开归档的 113007.xsch，经 View 菜单放大再缩小，横纵比例均为 1 → 1.3 → 1。 |
| [#39 快速插入](../tests/schematic/d10/probe.cpp) | 按 I 和点击 Tools → Quick insert 分别放置电阻，落点为 (−40,0) 和 (40,0)。无匹配或只匹配分类时搜索框保持可编辑，放置并按 Esc 后焦点回到画布。 |
| [失败后继续编辑属性](../tests/simulation/recovery/probe.cpp) | 在同一图纸的行为源属性对话框中修改表达式，四次仿真依次成功、中断、修正后成功、重复成功。中断轮保留诊断、禁用波形且未写出 RAW；后两轮网表均含修正后的表达式。 |

保存结果可从仓库根目录执行 `python tests/schematic/d4/check_saved.py docs/evidence/a-d14/d4-rc.xsch` 复核。[本次实际保存的图纸](evidence/a-d14/d4-rc.xsch)

**D15 同包验收。** 收到组长从冻结提交构建的 x86_64 HAP 后，记录包哈希、模拟器镜像和输入方式，在同一包上按上述交互顺序复测并保留图纸与截图。启动、最小化恢复及退出重启由组长验证；成员 A 另协助 C 复核缺库元件的界面提示。[D14 冻结与分工](https://github.com/xiaotaop/caneda-harmonyos/pull/51)
