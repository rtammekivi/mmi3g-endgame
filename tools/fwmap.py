#!/usr/bin/env python3
"""Build a component from sources and layouts that name another firmware's addresses. `derive` compares the two
firmware files and writes the address map: 'run <start> <end> <shift>' for ranges found in both, 'point <from> <to>'
for functions that differ but whose address is known, 'asm <address>' for functions no C source of ours matches, and
the F and R records (as in layout/*.bodies) of the target's own code. `apply` writes a source tree with every address
translated, its layouts named after the target firmware; an address without a counterpart gets a leading f."""
import argparse
import bisect
import os
import re
import shutil
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

WINDOW = 0x3000
NAME = re.compile(r"(?<![A-Za-z_])(FUN|d|s|A)_(0[89][0-9a-f]{6})(?![0-9a-f])")
HEXLIT = re.compile(r"\b0x(0?[89][0-9a-f]{6})\b")
DECLIT = re.compile(r"(?<![\w.])(1[3-6][0-9]{7})(?=[uUlL]*(?![\w.]))")
BARE = re.compile(r"(?<![0-9A-Za-z_])(0[89][0-9a-f]{6})(?![0-9A-Za-z_])")


class Image:
    def __init__(self, path):
        self.d = open(path, "rb").read()
        ph, n = struct.unpack_from("<I", self.d, 0x1C)[0], struct.unpack_from("<H", self.d, 0x2C)[0]
        self.segs, self.dyn = [], {}
        for i in range(n):
            t, off, va, _, fs, ms, _, _ = struct.unpack_from("<8I", self.d, ph + 32 * i)
            if t == 1:
                self.segs.append((va, off, fs, ms))
            elif t == 2:
                for k in range(0, fs, 8):
                    tag, v = struct.unpack_from("<II", self.d, off + k)
                    self.dyn.setdefault(tag, v)
        self.lo = min(s[0] for s in self.segs)
        self.hi = max(s[0] + s[3] for s in self.segs)
        self.end = max(s[0] + s[2] for s in self.segs)

    def off(self, a):
        for va, off, fs, _ in self.segs:
            if va <= a < va + fs:
                return off + a - va
        return None

    def get(self, a, b):
        o = self.off(a)
        return self.d[o:o + b - a] if o is not None else b""

    def word(self, a):
        o = self.off(a)
        return struct.unpack_from("<I", self.d, o)[0] if o is not None and o + 4 <= len(self.d) else None

    def plt(self):
        out, rel, size = {}, self.dyn[23], self.dyn[2]
        slots = {}
        for a in range(rel, rel + size, 12):
            got, info, _ = struct.unpack("<IIi", self.get(a, a + 12))
            s = self.off(self.dyn[5]) + struct.unpack("<I", self.get(self.dyn[6] + 16 * (info >> 8),
                                                                    self.dyn[6] + 16 * (info >> 8) + 4))[0]
            slots[got] = self.d[s:self.d.index(b"\0", s)].decode()
        for a in range(self.dyn[12] & ~3, (self.dyn[12] & ~3) + 28 * (len(slots) + 8), 4):
            n = slots.pop(self.word(a), None)
            if n is not None:
                out[a - 20] = n
        return out


class Map:
    def __init__(self, runs=(), points=()):
        self.runs = sorted(runs)
        self.starts = [r[0] for r in self.runs]
        self.points = dict(points)

    def at(self, a):
        i = bisect.bisect_right(self.starts, a) - 1
        if i >= 0 and a < self.runs[i][1]:
            return a + self.runs[i][2]
        return self.points.get(a)

    def bound(self, a):
        v = self.at(a)
        if v is None:
            v = self.at(a - 1)
            v = None if v is None else v + 1
        return v


def load_bodies(path):
    funcs, ranges, cur = {}, [], None
    for line in open(path):
        p = line.split()
        if p and p[0] == "F":
            cur = int(p[1], 16)
            funcs[cur] = p[2]
        elif p and p[0] == "R":
            ranges.append((int(p[1], 16), int(p[2], 16), cur))
    ranges.sort()
    return funcs, ranges


def align(x, y, ranges):
    shift, lost = {}, set()
    s, i, n = y.dyn[12] - x.dyn[12], 0, len(ranges)

    def same(r, c):
        return x.get(r[0], r[1]) == y.get(r[0] + c, r[1] + c)

    while i < n:
        r = ranges[i]
        if same(r, s) and (i == 0 or shift.get(ranges[i - 1][0]) == s or r[1] - r[0] > 12):
            shift[r[0]] = s
            i += 1
            continue
        found = None
        for j in range(i, min(n, i + 400)):
            a, b, _ = ranges[j]
            if b - a < 24:
                continue
            pat, lo = x.get(a, b), y.off(max(y.lo, a + s - WINDOW))
            hi, cands = lo + 2 * WINDOW + b - a, []
            p = y.d.find(pat, lo, hi)
            while p >= 0:
                cands.append(p - lo + max(y.lo, a + s - WINDOW) - a)
                p = y.d.find(pat, p + 2, hi)
            for c in sorted(cands, key=lambda c: abs(c - s)):
                k, total = j, 0
                while k < n and k < j + 12 and same(ranges[k], c):
                    total += ranges[k][1] - ranges[k][0]
                    k += 1
                if total >= 200 and k >= j + 4 or k == n:
                    found = (j, c)
                    break
            if found:
                break
        if not found:
            break
        j, c = found
        for r in ranges[i:j]:
            if same(r, c) and not same(r, s):
                shift[r[0]] = c
            elif same(r, s) and not same(r, c) and r[1] - r[0] > 12:
                shift[r[0]] = s
        s, i = c, j
    top, last = 0, None
    for r in ranges:
        if r[0] in shift:
            if r[0] + shift[r[0]] < top and shift[r[0]] != last:
                lost.update(q[0] for q in ranges if q[0] in shift and q[0] <= r[0]
                            and q[1] + shift[q[0]] > r[0] + shift[r[0]] and shift[q[0]] == last)
                lost.update(q[0] for q in ranges if q[0] >= r[0] and shift.get(q[0]) == shift[r[0]]
                            and q[0] + shift[q[0]] < top)
            if r[1] + shift[r[0]] > top:
                top, last = r[1] + shift[r[0]], shift[r[0]]
    return {a: s for a, s in shift.items() if a not in lost}


def merge(points):
    out = []
    for a, s in points:
        if out and out[-1][2] == s:
            out[-1][1] = a
        else:
            out.append([a, a, s])
    return out


def pools(ranges, shift):
    for r, q in zip(ranges, ranges[1:]):
        if r[0] in shift:
            for a in range((r[1] + 3) & ~3, q[0] - 3, 4):
                yield r, q, a, shift[r[0]]


def short_pools(x, y, ranges, shift):
    for r in ranges:
        if r[0] in shift:
            for a in range(r[0], r[1], 2):
                w = struct.unpack("<H", x.get(a, a + 2))[0]
                if w >> 12 == 9:
                    c = a + 4 + 2 * (w & 0xff)
                    if x.get(c, c + 2) != y.get(c + shift[r[0]], c + shift[r[0]] + 2):
                        yield r


def data_runs(x, y, ranges, shift, text_end):
    votes = {}
    for r, q, a, s in pools(ranges, shift):
        if shift.get(q[0]) != s:
            continue
        v, w = x.word(a), y.word(a + s)
        if v != w and text_end <= v <= x.hi and text_end - WINDOW <= w <= y.hi:
            votes[v] = w - v
    pts = sorted(votes.items())
    pts = [p for i, p in enumerate(pts) if not (0 < i < len(pts) - 1 and pts[i - 1][1] == pts[i + 1][1] != p[1])]
    return merge(pts)


def like(x, y, m, a, s):
    v, w = x.word(a), y.word(a + s)
    if v is None or w is None:
        return v is None and w is None
    return v == w or x.lo <= v <= x.hi and m.at(v) == w


def close(x, y, runs, ends, text):
    m = Map(text + [(a, b + 1, s) for a, b, s in runs])

    def fits(a, s):
        return like(x, y, m, a, s) or all(like(x, y, m, a + k, s) for k in range(4, 36, 4))

    def resume(e, limit, s):
        for a in range(e, min(limit, e + 0x40), 4):
            for d in sorted(range(-0x40, 0x44, 4), key=abs):
                words = {x.word(a + k) for k in range(0, 48, 4)}
                if len(words) > 6 and all(like(x, y, m, a + k, s + d) for k in range(0, 48, 4)):
                    return [a, a, s + d]
        return None

    out, i, runs = [], 0, list(runs)
    while i < len(runs):
        a, b, s = runs[i]
        nxt = runs[i + 1] if i + 1 < len(runs) else None
        limit = nxt[0] if nxt else ends[1]
        if nxt:
            limit = min(limit, nxt[0] + nxt[2] - s)
        e = (b + 4) & ~3
        while e < limit and fits(e, s):
            e += 4
        out.append([a if i else ends[0], min(e, max(limit, b + 1)), s])
        more = e < limit and resume(e, limit, s)
        if more:
            runs.insert(i + 1, more)
        i += 1
    for p, q in zip(out, out[1:]):
        while q[0] - 4 >= max(p[1], p[1] + p[2] - q[2]) and like(x, y, m, (q[0] & ~3) - 4, q[2]):
            q[0] = (q[0] & ~3) - 4
    return out


def hole_code(y, a, b, entries, before):
    pool, code, i = {}, [], a
    for c, e in before:
        for k in range(c, e, 2):
            w = struct.unpack("<H", y.get(k, k + 2))[0]
            if w >> 12 == 0xD:
                pool[(k & ~3) + 4 + 4 * (w & 0xff)] = 4
    for k in range((a + 3) & ~3, b - 3, 4):
        if y.lo + 0x8000 <= y.word(k) < y.hi:
            pool[k] = 4
    while i < b:
        if i in pool:
            i += pool[i]
            continue
        w = struct.unpack("<H", y.get(i, i + 2))[0]
        op, d = w >> 8, w & 0xff
        if op >> 4 == 0xD:
            pool[(i & ~3) + 4 + 4 * d] = 4
        elif op >> 4 == 9:
            pool.setdefault(i + 4 + 2 * d, 2)
        code.append(i)
        i += 2
    out, heads = [], sorted({e for e in entries if a <= e < b} | {code[0]} if code else ())
    for i in code:
        if i in heads or not out:
            out.append(["F", i])
            out.append(["R", i, i])
        elif out[-1][2] != i:
            out.append(["R", i, i])
        out[-1][2] = i + 2
    return out


def derive(args):
    x, y = Image(args.high), Image(args.other)
    funcs, ranges = load_bodies(args.bodies)
    text_end = next(int(p[3], 16) for p in map(str.split, open(args.link)) if p[:2] == ["section", ".text"])
    fini_end = max(r[1] for r in ranges if r[0] < text_end + 0x100)
    outside = sorted(a for a in funcs if a > x.end)
    ranges = [r for r in ranges if r[1] <= fini_end]
    names = {n: a for a, n in y.plt().items()}
    xplt = x.plt()
    plt = {a: names[n] - a for a, n in xplt.items() if n in names}
    stub = {a + k for a in xplt for k in range(0, 28, 2)}
    ranges = [r for r in ranges if r[0] not in stub]
    shift = align(x, y, ranges)
    lost = [r for r in ranges if r[0] not in shift]
    data = data_runs(x, y, ranges, shift, text_end)

    text = []
    for r in ranges:
        if r[0] not in shift:
            text.append(None)
        elif text and text[-1] and text[-1][2] == shift[r[0]]:
            text[-1][1] = r[1]
        else:
            text.append([r[0], r[1], shift[r[0]]])
    text = [t for t in text if t]
    data = close(x, y, data, (fini_end, x.hi + 1), [tuple(t) for t in text])
    m = Map([tuple(t) for t in text] + [tuple(d) for d in data])
    rstart = [r[0] for r in ranges]
    for i, t in enumerate(text):
        k = bisect.bisect_left(rstart, t[1])
        lim = min([fini_end] + rstart[k:k + 1] + sorted(stub)[:1] * (t[1] <= min(stub)))
        ylim = text[i + 1][0] + text[i + 1][2] if i + 1 < len(text) else fini_end + t[2]
        while t[1] < lim and t[1] + t[2] < ylim:
            a = t[1]
            step = 4 if a % 4 == 0 else 2
            if step == 2 and x.get(a, a + 2) != y.get(a + t[2], a + t[2] + 2) or step == 4 and not like(x, y, m, a, t[2]):
                break
            t[1] += step
    runs = [tuple(t) for t in text if t[1] > t[0]] + [tuple(d) for d in data]
    gone = set(xplt.values()) - set(names)
    kept = [a for a in outside if funcs[a] not in gone]
    runs += [(a, a + 4, outside[0] + 4 * i - a) for i, a in enumerate(kept)]
    runs += [(a, a + 28, s) for a, s in plt.items()]
    runs = [tuple(r) for r in merge_spans(runs)]
    m = Map(runs)

    points, asm = {}, {r[2] for r in lost}
    pairs = [(r, q, s, x.word(a), y.word(a + s)) for r, q, a, s in pools(ranges, shift)]
    pairs = [p for p in pairs if p[3] != p[4] and p[4] is not None]
    for r, q, s, v, w in pairs:
        if m.at(v) is None and v in funcs and (shift.get(q[0]) == s or v == q[0]) and y.lo <= w < text_end:
            points[v] = w
    ends = list(points.values())
    taken = {m.at(f) for f in funcs} | {w for w in ends if ends.count(w) > 1}
    points = {v: w for v, w in points.items() if w not in taken}
    m = Map(runs, points)
    asm |= {r[2] for r, _, _, v, w in pairs if m.at(v) != w}
    asm |= {r[2] for r in short_pools(x, y, ranges, shift)}
    asm |= {f for f in funcs if f not in xplt and f < text_end and f not in asm and (m.at(f) is None or f in points)}

    known = sorted((r[0] + shift[r[0]], r[1] + shift[r[0]]) for r in ranges if r[0] in shift)
    holes, pos = [], y.dyn[12]
    spans = sorted((a + s, b + s) for a, b, s in runs if a < fini_end)
    for a, b in spans:
        if a > pos:
            holes.append((pos, a))
        pos = max(pos, b)
    with open(args.map, "w") as f:
        for a, b, s in runs:
            f.write("run %08x %08x %+#x\n" % (a, b, s))
        for a, b in sorted(points.items()):
            f.write("point %08x %08x\n" % (a, b))
        for a in sorted(asm):
            f.write("asm %08x\n" % a)
        for a, b in holes:
            before = known[max(0, bisect.bisect_left(known, (a, 0)) - 64):bisect.bisect_left(known, (a, 0))]
            for r in hole_code(y, a, b, set(points.values()), before) if b - a >= 2 else ():
                f.write("F %08x FUN_%08x\n" % (r[1], r[1]) if r[0] == "F" else "R %08x %08x\n" % (r[1], r[2]))
    print("%d of %d code ranges, %d runs, %d points, %d functions stay asm, %d bytes in %d holes" % (
        len(shift), len(ranges), len(runs), len(points), len(asm), sum(b - a for a, b in holes), len(holes)))


def merge_spans(runs):
    out = []
    for a, b, s in sorted(runs):
        if out and out[-1][2] == s and out[-1][1] >= a:
            out[-1][1] = max(out[-1][1], b)
        else:
            out.append([a, b, s])
    return out


def load_map(path):
    runs, points, asm, extra = [], {}, set(), []
    for line in open(path):
        p = line.split("#", 1)[0].split()
        if not p:
            continue
        if p[0] == "run":
            runs.append((int(p[1], 16), int(p[2], 16), int(p[3], 16)))
        elif p[0] == "point":
            points[int(p[1], 16)] = int(p[2], 16)
        elif p[0] == "asm":
            asm.add(int(p[1], 16))
        else:
            extra.append(" ".join(p) + "\n")
    return Map(runs, points), asm, extra


def apply(args):
    m, asm, extra = load_map(args.map)
    root, name = os.path.abspath(args.root), args.name
    low = min(int(p[1], 16) for p in map(str.split, open(args.map)) if p[:1] == ["run"])

    def to(h, find=m.at):
        a = find(int(h, 16))
        return "f" + h[-7:] if a is None else "%08x" % a

    def source(t):
        t = NAME.sub(lambda r: r.group(1) + "_" + to(r.group(2), m.at if r.group(1) == "FUN" else m.bound), t)
        t = DECLIT.sub(lambda r: str(m.at(int(r.group(1))) or r.group(1)), t)
        return HEXLIT.sub(lambda r: "0x" + to(r.group(1).rjust(8, "0")) if int(r.group(1), 16) >= low else r.group(0), t)

    shutil.rmtree(args.tree, ignore_errors=True)
    os.makedirs(os.path.join(args.tree, "src"))
    os.makedirs(os.path.join(args.tree, "layout"))
    for d in os.listdir(root):
        if d not in ("src", "layout", "out", ".git"):
            os.symlink(os.path.join(root, d), os.path.join(args.tree, d))
    for d in ("src", "layout"):
        for f in os.listdir(os.path.join(root, d)):
            if f != name and not f.startswith(name + "."):
                os.symlink(os.path.join(root, d, f), os.path.join(args.tree, d, f))
    base = os.path.join(root, "src", name)
    for at, _, files in os.walk(base):
        to_dir = os.path.join(args.tree, "src", name, os.path.relpath(at, base))
        os.makedirs(to_dir, exist_ok=True)
        for f in files:
            path = os.path.join(to_dir, f)
            with open(os.path.join(at, f), encoding="latin-1", newline="") as i, \
                    open(path, "w", encoding="latin-1", newline="") as o:
                o.write(source(i.read()))
            shutil.copymode(os.path.join(at, f), path)

    def layout(ext):
        return open(os.path.join(root, "layout", "%s.%s%s" % (name, args.base, ext)))

    def write(ext, lines):
        with open(os.path.join(args.tree, "layout", "%s.%s%s" % (name, args.to, ext)), "w") as f:
            f.writelines(lines)

    out, live = [], True
    for line in layout(".bodies"):
        p = line.split()
        a = m.at(int(p[1], 16))
        if p[0] == "F":
            live = a is not None and int(p[1], 16) not in m.points
            if live:
                n = "FUN_%08x" % a if p[2] == "FUN_" + p[1] else source(p[2])
                out.append("F %08x %s\n" % (a, n))
        elif a is not None and m.at(int(p[2], 16) - 1) == a + int(p[2], 16) - 1 - int(p[1], 16):
            if not live:
                out.append("F %08x FUN_%08x\n" % (a, a))
                live = True
            out.append("R %08x %08x\n" % (a, a + int(p[2], 16) - int(p[1], 16)))
    write(".bodies", out + extra)
    out = []
    for line in layout(".cobjects"):
        p = line.split()
        if p and re.fullmatch("[0-9a-f]{8}", p[0]) and (int(p[0], 16) in asm or m.at(int(p[0], 16)) is None):
            continue
        out.append(source(BARE.sub(lambda r: to(r.group(1)), line)))
    write(".cobjects", out)
    for ext in (".link", ".placement", ".extern", ".jpegsyms"):
        out = []
        for line in layout(ext):
            find = m.bound if re.match("(section|object) |#", line) else m.at
            out.append(source(BARE.sub(lambda r: to(r.group(1), find), line)))
        write(ext, [line for line in out if not re.match(r"(import|gcname) \S+ f", line)])
    pinned = os.path.join(root, "layout", "%s.%s.pinned" % (name, args.base))
    if os.path.exists(pinned):
        out = []
        for line in open(pinned):
            r = re.match("#: patch FUN_([0-9a-f]{8})", line)
            if r and (int(r.group(1), 16) in asm or m.at(int(r.group(1), 16)) is None):
                sys.exit("%s: FUN_%s differs on %s" % (pinned, r.group(1), args.to))
            out.append(re.sub("^f0000000", "00000000", source(BARE.sub(lambda r: to(r.group(1)), line))))
        write(".pinned", out)
    write(".asm", ["%s\n" % to("%08x" % a) for a in sorted(asm)])


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    sub = ap.add_subparsers(dest="cmd", required=True)
    d = sub.add_parser("derive")
    d.add_argument("high", help="the firmware file the sources and layouts name")
    d.add_argument("other", help="the other firmware's file")
    d.add_argument("bodies")
    d.add_argument("link")
    d.add_argument("map")
    a = sub.add_parser("apply")
    a.add_argument("map")
    a.add_argument("root")
    a.add_argument("name")
    a.add_argument("base", help="the firmware the sources and layouts name")
    a.add_argument("to", help="the firmware to build for")
    a.add_argument("tree")
    args = ap.parse_args()
    (derive if args.cmd == "derive" else apply)(args)


if __name__ == "__main__":
    main()
