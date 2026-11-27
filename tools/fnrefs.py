#!/usr/bin/env python3
"""List what each PSSBSSProcess function in an address range references: imports, exported and internal functions,
strings and data, from its literal pool words."""
import bisect
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = os.path.join(ROOT, "firmware/3gh-k0257/0257_6---5th_3_MU9308_ifs-root_41/mnt/ifs-root/usr/bin/PSSBSSProcess")
BASE = 0x8040000


def main():
    if len(sys.argv) != 3:
        sys.exit("usage: fnrefs.py <start> <end>")
    lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
    d = open(BIN, "rb").read()
    u32 = lambda a: struct.unpack_from("<I", d, a - BASE)[0]
    dyn = 0x35CF00
    tags = {}
    for i in range(0, 0x128, 8):
        t, v = struct.unpack_from("<II", d, dyn + i)
        if t == 0:
            break
        tags.setdefault(t, v)
    symtab, strtab, jmprel, pltsz = tags[6], tags[5], tags[23], tags[2]
    name_at = lambda o: d[strtab - BASE + o:d.index(b"\0", strtab - BASE + o)].decode()
    nsyms = struct.unpack_from("<I", d, 0x80400E8 - BASE + 4)[0]
    names = {}
    for i in range(nsyms):
        nm, val, size, info, other, sh = struct.unpack_from("<IIIBBH", d, symtab - BASE + 16 * i)
        if sh not in (0, 0xFFF1) and val:
            names[val] = name_at(nm)
    gotname = {}
    for k in range(pltsz // 12):
        off, info, _ = struct.unpack_from("<IIi", d, jmprel - BASE + 12 * k)
        nm = struct.unpack_from("<I", d, symtab - BASE + 16 * (info >> 8))[0]
        gotname[off] = name_at(nm)
    for a in range(0x8046710, 0x8049360, 0x1C):
        names[a] = gotname.get(u32(a + 0x14), "?") + "@plt"
    for i in range(nsyms):
        nm, val, size, info, other, sh = struct.unpack_from("<IIIBBH", d, symtab - BASE + 16 * i)
        if sh == 20:
            names[val] = name_at(nm)

    funcs, regions = [], []
    for line in open(os.path.join(ROOT, "layout/PSSBSSProcess.bodies")):
        p = line.split()
        if p[0] == "F":
            funcs.append(int(p[1], 16))
    funcs.sort()
    gen = os.path.join(ROOT, "out/PSSBSSProcess/gen")
    if not os.path.exists(os.path.join(gen, "layout.txt")):
        subprocess.run([sys.executable, os.path.join(ROOT, "tools/asmtree.py"), "gen", BIN,
                        os.path.join(ROOT, "layout/PSSBSSProcess.bodies"), gen], check=True)
    for line in open(os.path.join(gen, "layout.txt")):
        p = line.split()
        if p[0] == "region" and p[1] == "seg0" and p[4] == "data":
            regions.append((int(p[2], 16), int(p[3], 16)))
    fset = set(funcs)
    for k, f in enumerate(funcs):
        if not lo <= f < hi:
            continue
        end = funcs[k + 1] if k + 1 < len(funcs) else hi
        refs = []
        for a, b in regions:
            if b <= f or a >= end:
                continue
            for x in range(max(a, f) + (-max(a, f)) % 4, min(b, end) - 3, 4):
                v = u32(x)
                if v in names:
                    refs.append(names[v])
                elif v in fset:
                    refs.append("FUN_%08x" % v)
                elif 0x823D16C <= v < 0x839CEF0:
                    s = d[v - BASE:d.index(b"\0", v - BASE)]
                    if s and all(32 <= c < 127 or c in (9, 10, 13) for c in s):
                        refs.append("s_%08x %r" % (v, s.decode()[:70]))
                    else:
                        refs.append("d_%08x" % v)
                elif 0x839DEF0 <= v < 0x83EB2D4:
                    refs.append("d_%08x" % v)
        print("%08x %s %d" % (f, names.get(f, "FUN_%08x" % f), end - f))
        for r in refs:
            print("    " + r)


if __name__ == "__main__":
    main()
