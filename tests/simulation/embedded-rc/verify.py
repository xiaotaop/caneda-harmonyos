"""Check the RAW files produced by the Caneda embedded RC probe."""

import argparse
from pathlib import Path


def read_trace(path):
    header, data = path.read_text().split("\nValues:", 1)
    variables = header.split("\nVariables:", 1)[1]
    names = [line.split()[1] for line in variables.splitlines() if line.strip()]
    count_line = next(line for line in header.splitlines() if line.startswith("No. Points:"))
    points = int(count_line.partition(":")[2])
    values = [float(line.split()[-1]) for line in data.splitlines() if line.strip()]
    assert points == 719 and len(values) == points * len(names), path
    time, out = names.index("time"), names.index("v(out)")
    stride = len(names)
    trace = list(zip(values[time::stride], values[out::stride]))
    assert trace[0][0] == 0 and trace[-1][0] == 0.007, path
    assert all(a[0] < b[0] for a, b in zip(trace, trace[1:])), path
    return trace


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runs", type=Path)
    parser.add_argument("probe_log", type=Path)
    args = parser.parse_args()
    cases = [line.split() for line in args.probe_log.read_text().splitlines()
             if line.startswith("rc-")]
    assert [name for name, _ in cases] == [
        "rc-original.xsch", "rc-invalid.xsch", "rc-edited.xsch", "rc-original.xsch"
    ], cases
    assert len({directory for _, directory in cases}) == 4, cases
    traces = []
    for name, directory in cases:
        result = args.runs / directory / "result.raw"
        if name == "rc-invalid.xsch":
            assert not result.exists(), result
            diagnostics = result.with_name("simulation.log").read_text()
            assert "invalid" in diagnostics and "Error" in diagnostics, diagnostics
            print(f"{name}: diagnostic preserved, no RAW produced")
            continue
        trace = read_trace(result)
        # Analytical 7 ms values for the 1 us ramp and 2 ms / 1 ms time constants.
        expected = 4.751002414 if name == "rc-edited.xsch" else 4.987600040
        assert abs(trace[-1][1] - expected) < 0.003, (name, trace[-1])
        traces.append(trace)
        print(f"{name}: {len(trace)} points, v(out) at 7 ms is {trace[-1][1]:.9f} V")
    assert traces[0] == traces[2], "retry changed the original RC trace"


if __name__ == "__main__":
    main()
