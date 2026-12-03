#!/usr/bin/env python3
"""Compare transient RAW traces from the same deck and sampling grid."""

import argparse
import math

from check_raw_checkpoints import read_raw


def read_trace(path):
    header, names, rows = read_raw(path)
    if header.get("Flags") != "real":
        raise ValueError(f"{path}: expected real-valued samples")
    if len(names) != len(set(names)) or len(rows) < 2:
        raise ValueError(f"{path}: expected distinct variables and at least two samples")
    columns = {}
    for channel in ("time", "v(in)", "v(out)"):
        if channel not in names:
            raise ValueError(f"{path}: missing {channel}")
        index = names.index(channel)
        columns[channel] = [values[index] for _, values in rows]
    if any(index != expected for expected, (index, _) in enumerate(rows)):
        raise ValueError(f"{path}: nonconsecutive point indices")
    if any(not math.isfinite(value) for column in columns.values() for value in column):
        raise ValueError(f"{path}: non-finite sample")
    times = columns["time"]
    if any(before >= after for before, after in zip(times, times[1:])):
        raise ValueError(f"{path}: sampling times must increase strictly")
    return columns


def ripple(trace, start, stop):
    times = trace["time"]
    if not times[0] <= start < stop <= times[-1]:
        raise ValueError("ripple window must be inside the sampled interval")
    values = [value for time, value in zip(times, trace["v(out)"])
              if start <= time <= stop]
    if len(values) < 2:
        raise ValueError("ripple window has fewer than two points")
    low, high = min(values), max(values)
    return len(values), low, high, high - low


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("ohos_raw")
    parser.add_argument("desktop_raw")
    parser.add_argument("--ripple-window", nargs=2, type=float, metavar=("START_S", "STOP_S"))
    args = parser.parse_args()
    tolerance = 1e-9
    try:
        ohos = read_trace(args.ohos_raw)
        desktop = read_trace(args.desktop_raw)
        if ohos["time"] != desktop["time"]:
            raise ValueError("sampling grids differ")
        times = ohos["time"]
        print(f"{len(times)} identical sampling times from {times[0]:g} to {times[-1]:g} s")
        for channel in ("v(in)", "v(out)"):
            delta = max(abs(a - b) for a, b in zip(ohos[channel], desktop[channel]))
            print(f"{channel}: max |OHOS - desktop| = {delta:.9g} V")
            if delta > tolerance:
                raise ValueError(f"{channel}: exceeds {tolerance:g} V comparison tolerance")
        if args.ripple_window:
            for label, trace in (("OHOS", ohos), ("desktop", desktop)):
                count, low, high, span = ripple(trace, *args.ripple_window)
                print(f"{label}: {count} ripple samples, min={low:.9f} V, "
                      f"max={high:.9f} V, peak-to-peak={span:.9f} V")
        print(f"PASS: both voltage traces match within {tolerance:g} V")
    except (OSError, ValueError, KeyError, IndexError, AssertionError) as error:
        parser.exit(1, f"Could not compare traces: {error or 'invalid RAW header'}\n")


if __name__ == "__main__":
    main()
