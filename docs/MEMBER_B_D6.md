# 成员 B · D6 仿真输入与结果接口

2026-11-29 核对 Caneda 主分支 `a7e4077` 的仿真入口。下一轮联调使用已经在应用内验证的 libngspice，以 RC 瞬态结果贯通网表和波形窗口。[D4 包内验证](https://github.com/xiaotaop/caneda-harmonyos/pull/14)

| 接口 | 当前行为和联调约定 |
|---|---|
| 原理图 → 网表 | [FormatSpice](../src/fileformats.cpp#L1075) 默认把 `.net` 写到原理图旁边。鸿蒙包内样例位于只读资源目录，仿真入口需要能指定输出路径并验证导出成功。以已验证可写的应用私有存储为根，每次运行单独创建目录，并使用固定的 `input.net` 文件名。原理图路径仍用于工程上下文，不能用来推导此次输出。 |
| 网表 → 引擎 | [SchematicDocument::simulate](../src/idocument.cpp#L511) 当前调用外部程序。鸿蒙集成在一个工作线程中按次串行使用 libngspice。把当前次的网表路径交给引擎，清除旧 plot，捕获诊断。瞬态成功需要新 plot 及有效的数据列。D7 用固定 RC 检查包内调用和回传，D8 再接通 Caneda 导出的网表。 |
| 引擎 → 曲线 | 首轮只用一个真实瞬态 plot，首列 `time` 为秒，`v(out)` 为伏。结果文件采用 ASCII `.raw`。打开当前任务实际写出的路径，由 [SimulationDocument::load](../src/idocument.cpp#L1004) 和现有 Qwt 视图显示。 |
| 失败与重试 | 本次网表、日志和 RAW 由运行目录关联。失败时显示诊断且不打开旧波形。F6/F7/F8 当前从活动文档路径派生文件名，接入时应指向所属文档的最近一次运行。结果窗口需要读取文件期间，保留对应运行目录。 |

应用私有目录的前提已有 x86_64 Caneda 另存和重开证据。桌面样例工具已复跑 RC 与二极管整流，分别得到 719 点和 6008 点，仓库中的五个 RC 点和三个整流点均通过。样例工具生成的网表和正式 Caneda 的 C++ 导出需要在统一 HAP 连续验证。[成员 C 的应用存储复验](MEMBER_C_D5_SAMPLES_ACCEPTANCE.md) · [样例验收数据](../tests/files/samples/expected.json)

## ASCII RAW 与 Qwt 回归

libngspice 的 `write` 在 ASCII RAW 的相邻采样点间写空行。Caneda 按每个变量一行读取，旧逻辑会将空行当成数值零，之后交错读取时间和电压。此次修复在读取每一项时跳过空行。二进制读取走现有独立入口。D7/D9 仍要验证统一 HAP 跑通与失败提示，尤其要在打开波形前拒绝截断的结果。[D5 原始 HAP 与桌面 RAW](MEMBER_B_D5.md)

以下命令在安装了 Qt 5、Qwt 开发库且已构建和安装桌面 Caneda 的 Linux 环境运行。将 `caneda` 设为安装产物的绝对路径。探针通过应用自己的打开文件路径读取每份归档，再直接导出可见 Qwt 曲线的数据点。

```sh
checkout="$PWD"
work=$(mktemp -d)
(cd "$work" && qmake "$checkout/tests/simulation/raw-chart/probe.pro" && make)
for name in arm64-hap desktop-fixed desktop-schematic; do
  gzip -dc "docs/evidence/b-d5/$name.raw.gz" > "$work/$name.raw"
  QT_QPA_PLATFORM=offscreen QT_PLUGIN_PATH="$work/plugins" \
    CANEDA_RAW_TRACE="$work/$name.tsv" \
    "$caneda" -plugin caneda_raw_chart "$work/$name.raw"
done
python3 - "$work" <<'PY'
from pathlib import Path
import runpy
import sys

work = Path(sys.argv[1])
expected = runpy.run_path("tests/simulation/check_rc.py")["read_rc_raw"](
    work / "arm64-hap.raw"
)
for name in ("arm64-hap", "desktop-fixed", "desktop-schematic"):
    path = work / f"{name}.tsv"
    rendered = [tuple(map(float, line.split())) for line in path.read_text().splitlines()]
    assert len(expected) == 719 and rendered == expected, name
    print(f"PASS {name}: Qwt matches all {len(rendered)} samples")
PY
```
