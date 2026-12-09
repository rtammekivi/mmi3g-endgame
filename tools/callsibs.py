#!/usr/bin/env python3
"""Rank the functions of a firmware binary by how closely their call sequence matches each given function's: `jsr`
targets come from the literal loaded into the call register, `bsr` targets from the displacement. Function ranges
come from layout/<name>.bodies; `C` marks an address that starts a C object in layout/<name>.cobjects."""
import difflib
import os
import struct
import sys

if len(sys.argv) < 4:
    sys.exit("usage: callsibs.py <name> <firmware-bin> <addr>...")
root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
name_, fw = sys.argv[1:3]
d = open(fw, "rb").read()
ph = struct.unpack_from("<I", d, 0x1C)[0]
segs = []
for i in range(struct.unpack_from("<H", d, 0x2C)[0]):
    t, off, va, _, fs, _, _, _ = struct.unpack_from("<8I", d, ph + 32 * i)
    if t == 1:
        segs.append((va, off, fs))


def rd(a, n):
    for va, off, fs in segs:
        if va <= a < va + fs:
            return d[off + a - va:off + a - va + n]
    return None


funcs, order, cur = {}, [], None
for line in open(os.path.join(root, "layout", name_ + ".bodies")):
    p = line.split()
    if p[0] == "F":
        cur = int(p[1], 16)
        funcs[cur] = [p[2], []]
        order.append(cur)
    elif p[0] == "R" and cur is not None:
        funcs[cur][1].append((int(p[1], 16), int(p[2], 16)))
names = {a: f[0] for a, f in funcs.items()}
cobj = set()
cpath = os.path.join(root, "layout", name_ + ".cobjects")
if os.path.exists(cpath):
    cobj = {int(line.split()[0], 16) for line in open(cpath) if line.strip()}


def calls(a):
    out, size = [], 0
    for s, e in funcs[a][1]:
        size += e - s
        lit = {}
        for pc in range(s, e, 2):
            w = rd(pc, 2)
            if w is None:
                break
            op = struct.unpack("<H", w)[0]
            if op >> 12 == 0xD:
                v = rd((pc & ~3) + 4 + (op & 0xFF) * 4, 4)
                if v:
                    lit[(op >> 8) & 15] = struct.unpack("<I", v)[0]
            elif op >> 12 == 4 and op & 0xFF in (0x0B, 0x2B):
                t = lit.get((op >> 8) & 15)
                out.append(names.get(t, "%08x" % t if t else "?"))
            elif op >> 12 == 0xB:
                disp = op & 0xFFF
                t = pc + 4 + (disp - 0x1000 if disp & 0x800 else disp) * 2
                out.append(names.get(t, "%08x" % t))
    return out, size


seqs = {a: calls(a) for a in order}
for arg in sys.argv[3:]:
    a = int(arg, 16)
    s, sz = seqs[a]
    res = []
    for b in order:
        s2, sz2 = seqs[b]
        if b == a or not s2 or abs(sz2 - sz) > max(sz, sz2) * 0.4:
            continue
        res.append((difflib.SequenceMatcher(None, s, s2, autojunk=False).ratio(), b))
    res.sort(reverse=True)
    print("%08x %s size %d, %d calls" % (a, names[a], sz, len(s)))
    for r, b in res[:6]:
        print("  %.2f %08x %s size %d %s" % (r, b, names[b], seqs[b][1], "C" if b in cobj else ""))
