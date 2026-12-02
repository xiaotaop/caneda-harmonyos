# 成员 B · D9 波形显示和 RAW 取回

2026-12-02。x86_64 Alpha 已在 API 26 PC 模拟器从发起原理图打开 RC 和整流的波形。另一次同包回归中，重启并打开私有目录的 2 kΩ RC 后重新仿真，窗口显示 `v(in)`、`v(out)`，日志记录 719 点。[组长的 Alpha 波形记录](LEADER_D9_ALPHA_PR30.md) · [重启复测](LEADER_D9_FILE_BRIDGE.md)

## 查看和取回结果

1. 在原理图选择 **Tools → Simulate**。成功后从同一原理图选择 **Tools → View circuit simulation**。瞬态图以秒和伏标注时间轴与电压轴。重新运行时清除该图纸上一轮的提示，失败仍保留本轮日志。
2. 波形标签处于活动状态时，在鸿蒙选择 **File → Save as to App Storage…**，把 RAW 另存到应用私有目录的根，例如 `rc-2k.raw`。另存复制原始 RAW 的完整字节，已打开的波形标签仍指向本轮结果。
3. 用 HDC 取回该副本。下面使用组长验收记录中的应用文件目录，`<target>` 为对应调试设备。

```sh
hdc -t <target> file recv /data/app/el2/100/base/com.caneda.desktop/files/rc-2k.raw ./rc-2k.raw
```

本机的 Linux 回归已走同一个另存实现，确认导出副本与源 RAW 字节一致。新版本在 x86_64 模拟器上的另存和 HDC 取回仍待复验。

## 数据到窗口的回归

按 [D8 桌面步骤](MEMBER_B_D8.md#桌面复跑) 生成原始与 2 kΩ RC 的 RAW。D8 探针也断言每次成功或失败后只显示一条仿真提示。再按 [D6 的 qmake 步骤](MEMBER_B_D6.md#ascii-raw-与-qwt-回归) 构建波形探针。将 `CANEDA_RAW_TRACE` 设为 TSV 路径，并可设置 `CANEDA_RAW_COPY` 为新的 `.raw` 路径。探针读实际 Qwt 曲线，并通过 **File → Save as…** 另存时，可用 `cmp` 核对原文件和副本。

原始与修改后的 `v(out)` 各 719 点。Qwt 的每个时间和电压均与对应 RAW 逐点一致。7 ms 时，1 kΩ 的输出为 4.987600721 V，2 kΩ 的输出为 4.751004588 V。[本机回归记录](evidence/b-d9/desktop-waveform.txt)
