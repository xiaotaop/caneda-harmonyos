# 成员 B · D7 固定 RC 包内运行与回传

2026-11-30，使用独立调试应用 `com.example.canedangspiceprobe` 验证包内 libngspice。生成器增加 `--fixed-rc`，把仓库的 [rc-step.cir](../tests/simulation/rc-step.cir) 原样打包。省略该选项时仍从 RC 样例生成网表。

| ABI | 产物与验收 |
|---|---|
| arm64-v8a | 同一份调试 HAP 已在 MateBook Pro 模拟器上安装运行，API 26。HAP SHA-256 为 `7a6cfb4cbeb445955c8e040c4af5b47d64af81dd4701da88f294ac4ad536adbb`。 |
| x86_64 | 调试 HAP 已构建，核对了压缩包完整性、固定网表及 libngspice、探针和 C++ 运行库的 ELF 架构。SHA-256 为 `aac27c5aeb26b392998275e86b85c1f604179e911ecd7db580667ec57bf01941`。待在 x86_64 PC 模拟器安装运行并取回本次结果。 |

arm64 模拟器的应用进程在私有目录完成固定 RC → 坏网表 → 固定 RC 重试。坏网表报告 `unknown subckt`，plot 保持为 `const`。通过 HDC 取回的网表与仓库固定网表逐字节一致，首轮和重试的 RAW 也逐字节一致。两份 RAW 的五个检查点最大误差约 22 µV，容差 3 mV。全部 719 个 `time` 和 `v(out)` 数据对与 [D5 桌面固定网表结果](evidence/b-d5/desktop-fixed.raw.gz) 一致。[应用日志和独立数值复核](evidence/b-d7/arm64-fixed-rc.txt) · [首轮原始 RAW](evidence/b-d7/arm64-fixed-rc.raw.gz)

## x86_64 复测

按[探针构建说明](../tests/simulation/ohos-hap/README.md#构建与复测)选择 x86_64 构建输入，并在 `prepare.py` 命令末尾加 `--fixed-rc`。现成产物名为 `caneda-d7-fixed-rc-x86_64.hap`。安装前核对上表 SHA-256、HDC 目标及 ABI。

1. 在 x86_64 模拟器安装调试 HAP，启动 `com.example.canedangspiceprobe` 的 `EntryAbility`。
2. 使用 `hdc -t <target> shell hilog -x -T CanedaSpice` 确认本次新的 `rc-…` 目录。取回其中的 `rc-lowpass.net`、`shared.raw` 和 `shared-retry.raw`，核对网表 SHA-256，并分别运行 `python tests/simulation/check_rc.py --raw <文件>`。
3. 保存新运行的日志和 RAW。通过条件是首轮与重试各 719 点、五点误差在 3 mV 内、坏网表不留下上次 plot。

统一 Caneda HAP 的 C++ 网表导出和 Qwt 波形联调仍待完成。组长记录的 x86_64 Caneda 包没有 libngspice，本次独立探针为这条链路提供 ABI 相同的引擎验证包。[组长 D7 集成记录](LEADER_D7_INTEGRATION.md)
