#!/usr/bin/env python3
"""Cut the literal pool words that PC-relative loads point at out of a bodies file's code ranges, so that
asmtree/linkasm see them as data."""
import argparse
import struct


def segments(d):
    ph = struct.unpack_from("<I", d, 0x1C)[0]
    out = []
    for i in range(struct.unpack_from("<H", d, 0x2C)[0]):
        t, off, va, _, fs, ms, fl, _ = struct.unpack_from("<8I", d, ph + 32 * i)
        if t == 1 and fl & 1:
            out.append((off, va, fs))
    return out


def targets(d, segs, code):
    out = {}
    for a, b, _ in code:
        off = next((o + a - v for o, v, fs in segs if v <= a and b <= v + fs), None)
        if off is None:
            continue
        for pc in range(a, b - 1, 2):
            op = struct.unpack_from("<H", d, off + pc - a)[0]
            if op >> 12 == 0xD or op >> 8 == 0xC7:
                out[((pc & ~3) + 4 + (op & 0xFF) * 4)] = 4
            elif op >> 12 == 0x9:
                out.setdefault(pc + 4 + (op & 0xFF) * 2, 2)
    return out


def carve(ranges, cut):
    marks = sorted(cut.items())
    res = []
    import bisect
    starts = [m[0] for m in marks]
    for a, b, f in ranges:
        k = bisect.bisect_left(starts, a - 3)
        cur = a
        while k < len(marks) and marks[k][0] < b:
            t, n = marks[k]
            k += 1
            if t + n <= cur:
                continue
            if t > cur:
                res.append((cur, t, f))
            cur = max(cur, t + n)
        if cur < b:
            res.append((cur, b, f))
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("binary")
    ap.add_argument("bodies")
    args = ap.parse_args()
    d = open(args.binary, "rb").read()
    segs = segments(d)
    funcs, ranges = [], []
    cur = None
    for line in open(args.bodies):
        p = line.split()
        if p[0] == "F":
            cur = (int(p[1], 16), p[2])
            funcs.append(cur)
        else:
            ranges.append((int(p[1], 16), int(p[2], 16), cur))
    gaps = []
    pos = None
    for a, b, f in sorted(ranges):
        if pos is not None and a > pos:
            gaps.append((pos, a, None))
        pos = b if pos is None else max(pos, b)
    code = ranges
    for _ in range(4):
        code = carve(ranges, targets(d, segs, code + carve(gaps, targets(d, segs, code))))
    byf = {}
    for a, b, f in code:
        byf.setdefault(f, []).append((a, b))
    for f in funcs:
        print("F %08x %s" % f)
        for a, b in sorted(byf.get(f, [])):
            print("R %08x %08x" % (a, b))


if __name__ == "__main__":
    main()
