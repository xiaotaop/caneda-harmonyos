#!/usr/bin/env python3
"""Compare ASCII ngspice raw checkpoints from expected.json (nearest sample)."""
import gzip, json, sys
from bisect import bisect_left

def read_raw(path):
    opener = gzip.open if path.endswith('.gz') else open
    with opener(path, 'rt', encoding='utf-8') as f:
        header = {}
        for line in f:
            key, sep, value = line.partition(':')
            if not sep:
                raise SystemExit('bad header line: ' + line.rstrip())
            if key == 'Variables':
                break
            header[key.strip()] = value.strip()
        if header.get('Plotname') != 'Transient Analysis':
            raise SystemExit('not a transient plot: ' + str(header.get('Plotname')))
        nvars = int(header['No. Variables'])
        npoints = int(header['No. Points'])
        names = []
        for _ in range(nvars):
            parts = f.readline().split()
            names.append(parts[1])
        assert f.readline().strip() == 'Values:'
        rows = []
        pending = None
        idx = None
        for line in f:
            fields = line.split()
            if not fields:
                continue
            if pending is None:
                idx = int(fields[0])
                pending = [float(fields[1])]
            else:
                pending.append(float(fields[0]))
            if len(pending) == nvars:
                rows.append((idx, pending))
                pending = None
        if pending is not None:
            raise SystemExit('truncated point %r' % idx)
        if len(rows) != npoints:
            raise SystemExit('point count mismatch: header says %d, file has %d '
                             '(first time %g, last time %g)'
                             % (npoints, len(rows), rows[0][1][0] if rows else float('nan'),
                                rows[-1][1][0] if rows else float('nan')))
    return header, names, rows

def main():
    raw_path, expected_path, key = sys.argv[1], sys.argv[2], sys.argv[3]
    header, names, rows = read_raw(raw_path)
    def find(*cands):
        for c in cands:
            if c in names:
                return names.index(c)
        raise SystemExit('missing %s in: %r' % (cands, names))
    ti = find('time')
    vi = find('v(out)', 'out')
    times = [r[1][ti] for r in rows]
    print(f'raw: {raw_path}')
    print(f'plot={header["Plotname"]} vars={header["No. Variables"]} points={len(rows)} '
          f't=[{times[0]:.6g}, {times[-1]:.6g}]')
    print(f'columns: {", ".join(names)}')
    checkpoints = json.load(open(expected_path, encoding='utf-8'))[key]['checkpoints']
    worst = 0.0
    failed = 0
    print(f'{"time(s)":>10} {"sample(s)":>10} {"measured":>10} {"expected":>10} {"diff":>9} {"tol":>7}  result')
    for cp in checkpoints:
        t = cp['time']
        if t < times[0] or t > times[-1]:
            print(f'checkpoint {t:.6f} s is outside the sampled range '
                  f'[{times[0]:.6f}, {times[-1]:.6f}] s', file=sys.stderr)
            return 1
        i = bisect_left(times, t)
        if i <= 0 or i >= len(times):
            i = min(max(i, 0), len(times) - 1)
        else:
            i = i if abs(times[i] - t) <= abs(times[i-1] - t) else i - 1
        # Never substitute a distant sample for a checkpoint: the netlist uses
        # tmax = 10 us, so the nearest sample must be within one max step.
        if abs(times[i] - t) > 10.1e-6:
            print(f'checkpoint {t:.6f} s has no sample within 10.1 us '
                  f'(nearest {times[i]:.6f} s)', file=sys.stderr)
            return 1
        measured = rows[i][1][vi]
        diff = abs(measured - cp['value'])
        ok = diff <= cp['tolerance']
        worst = max(worst, diff)
        failed += 0 if ok else 1
        print(f'{t:10.6f} {times[i]:10.6f} {measured:10.6f} {cp["value"]:10.6f} {diff:9.6f} {cp["tolerance"]:7.3f}  {"PASS" if ok else "FAIL"}')
    print(f'worst |diff| = {worst:.6f} V, {len(checkpoints)-failed}/{len(checkpoints)} within tolerance')
    return 1 if failed else 0

if __name__ == '__main__':
    raise SystemExit(main())
