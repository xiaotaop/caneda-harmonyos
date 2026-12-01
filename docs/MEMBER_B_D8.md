# 成员 B · D8 接通 Caneda 网表

2026-12-01。构建时指定 `CANEDA_NGSPICE_STAGE` 后，原理图的 **Tools → Simulate** 使用进程内 libngspice。Caneda 自己的 `FormatSpice` 导出完整网表，并写入本次运行目录的 `input.net`。原理图目录可以只读。鸿蒙使用 Qt 已验证的应用私有 `HomeLocation`，每次创建独立的 `simulations/run-…` 目录。

引擎在后台串行处理网表。成功时生成 `result.raw`，通过发起原理图的 **Tools → Open Simulation** 手动打开。失败仍可从该原理图打开网表及诊断日志，且不会打开上一次的波形。发起后切换标签不改变运行目录归属。

## x86_64 调试包

沿用 [Caneda 调试 HAP 的构建命令](../platform/harmonyos/README.md#build-and-locate-the-hap)，加上 `-NgspiceStage <x86_64 shared/stage>`。该目录使用 [ngspice 交叉编译脚本](../scripts/ohos/README.md) 的 shared 产物，包含 `libngspice.so`、`sharedspice.h` 和 `NGSPICE-COPYING`。打包脚本会核对运行库的 x86_64 架构并把其许可证放入资源目录。

安装后打开包内原始 RC 例程，触发 Simulate。记录应用私有目录中新产生的网表、日志和 RAW，确认网表含有 `RR1 in out 1k`、`.tran` 与 `.end`。换为 `2k` 再运行，确认从本次导出的网表得到不同的波形。D8 的本机实测使用 Linux Caneda 和 libngspice 36，鸿蒙 x86_64 的统一 HAP 打包、安装与运行待在团队 Windows/DevEco 环境核验。[D7 独立探针证据](MEMBER_B_D7.md)

## 桌面复跑

在 Linux 安装 Qt 5、Qwt 和 libngspice 的开发包。用 `-DCANEDA_NGSPICE_STAGE=<目录>` 配置并安装 Caneda，该目录放置 libngspice.so 和 sharedspice.h（可用符号链接）。以下命令从仓库根目录运行，`caneda` 为带该选项的安装产物绝对路径。

```sh
checkout="$PWD"
work=$(mktemp -d)
mkdir "$work/probe" "$work/samples" "$work/config"
(cd "$work/probe" && qmake "$checkout/tests/simulation/embedded-rc/probe.pro" && make)
sample=tests/files/samples/rc-lowpass/rc-lowpass.xsch
cp "$sample" "$work/samples/rc-original.xsch"
sed 's/name="R" value="1k"/name="R" value="2k"/' "$sample" > "$work/samples/rc-edited.xsch"
sed 's/name="R" value="1k"/name="R" value="invalid"/' "$sample" > "$work/samples/rc-invalid.xsch"
chmod a-w "$work"/samples/*.xsch
export XDG_DATA_HOME="$work/app data" XDG_CONFIG_HOME="$work/config"
export QT_QPA_PLATFORM=offscreen QT_PLUGIN_PATH="$work/probe/plugins"
export CANEDA_D8_RUNS="$XDG_DATA_HOME/Caneda/Caneda/simulations"
"$caneda" -plugin caneda_embedded_rc "$work"/samples/*.xsch > "$work/probe.log" 2>&1
python3 tests/simulation/embedded-rc/verify.py "$CANEDA_D8_RUNS" "$work/probe.log"
```

原始和 2 kΩ RC 均得到 719 点，在 7 ms 时分别为 4.987600721 V 和 4.751004588 V。无效电阻值留下 ngspice 日志但没有出 RAW。重试与第一次的原始 RC 数据逐点一致。桌面手动打开动作只打开成功运行的 RAW。[复跑输出](evidence/b-d8/desktop-embedded-rc.txt)
