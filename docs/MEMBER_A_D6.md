# D6 仿真入口与界面状态

11 月 29 日，成员 A 在 Windows Caneda 上打开仓库 RC 样例，点击工具栏的 Simulate，实测了默认后端不可用时的界面。当前主分支 `937f8f71` 已包含成员 B 的 ASCII RAW 修复。此次桌面操作沿用 D1 固定构建 `e0c11869`（Qt 5.15.2、Windows x86_64），覆盖启动仿真的一侧；成功运行后的波形读取采用 B 在 #21 的验证结果。[桌面构建记录](MEMBER_A_D1.md) · [B 的网表及结果接口](MEMBER_B_D6.md)

## 从原理图启动

1. 在新目录放一份 [rc-lowpass.xsch](../tests/files/samples/rc-lowpass/rc-lowpass.xsch)，用 Caneda 打开。保持默认仿真命令，让测试进程的 PATH 中没有 ngspice 可执行文件。
2. 在原理图处于活动状态时点击工具栏的 Simulate。该按钮和 Tools → Simulate 绑定同一 QAction。此次运行读到它的默认快捷键为 F5；本次实际输入为工具栏点击。
3. 原图出现 **Missing simulator backend...**，活动文档标题保持不变。退出后与输入样例核对，图纸内容相同，目录中没有生成同名 `.net`、`.log` 或 `.raw`。插件退出码为 0。[实际窗口](evidence/a-d6/missing-backend.png) · [动作与提示记录](evidence/a-d6/entry.json)

成员 C 在 API 26、x86_64 的 D4 包中，打开含悬空线的图纸后点击仿真，也在生成网表前看到了相同提示。[C 的模拟器截图](evidence/c-d4/b7-simulate-attempt.jpeg)。A 的模拟器复测仍待 [#13 调试包](https://github.com/xiaotaop/caneda-harmonyos/pull/13#issuecomment-7208452660)。

## 当前实现与联调判据

| 阶段 | 当前主分支的界面行为 | 与 B 对接时核对 |
|---|---|---|
| 启动前 | Simulate 针对当前文档。原理图先探测默认外部 ngspice，再依次检查文件名、地和仿真指令；任一步失败便返回并显示对应提示。 | 接入鸿蒙包内引擎时，避免外部程序探测拦住可用的 libngspice。保留原理图检查和可读的失败原因。 |
| 运行中 | 原理图向相邻目录导出网表并启动 QProcess，等待完成信号；入口未检查网表导出的返回值。当前流程允许用户在运行时切换文档。 | 为本次提交的原理图关联独立可写目录和 `input.net`；导出失败时终止。串行运行期间再次点击或切换标签，均不得让结果落到另一张图上。 |
| 成功 | 外部进程以 0 退出后按源文档路径打开同名 `.raw`。B 已在其桌面测试中核对 Qwt 的 719 个 RC 采样点。 | 只打开本次生成并校验过的 ASCII RAW，显示以秒为横轴、以伏为单位的 `v(out)`。 |
| 失败与重试 | 非零退出时在当时活动的视图显示错误、日志和网表入口。Tools 下 F6、F7、F8 分别按当前文档名查找波形、日志、网表；F8 只打开文件。 | 失败时保留所属原理图和本次诊断，避免展示旧波形。重试成功后再更新对应文档的结果入口。 |

除上节的缺后端路径外，表中当前行为来自源码核对。统一 HAP 的成功仿真、运行中切换文档、失败后重试仍待联调。[界面入口](../src/mainwindow.cpp) · [前置检查与完成回调](../src/idocument.cpp)

## 重跑桌面检查

使用 D1 的同一 Qt 5.15.2 和 MinGW 8.1.0 环境。在空构建目录运行 `qmake <仓库>/tests/schematic/d6/probe.pro -spec win32-g++ CONFIG+=release` 和 `mingw32-make -f Makefile.Release`。将构建目录下的 `plugins` 和 Qt 的 `plugins` 加入 `QT_PLUGIN_PATH`，设置 `QT_QPA_PLATFORM=windows`。将 `CANEDA_D6_OUTPUT` 设为新建的输出目录，在其中复制一份 RC 样例，然后用 D1 可执行文件运行 `caneda.exe -plugin caneda_d6 <RC副本的绝对路径>`。等待应用退出后，核对日志、截图及样例目录。[测试插件](../tests/schematic/d6/probe.cpp)
