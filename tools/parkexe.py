#!/usr/bin/env python3
"""Write a function of a non-PIC executable as an asm body for tools/splicefn.py (then tools/parkspec.py):
instructions as `.short`, literal pool words by symbol where the rebuilt link has one at that value (an import's PLT
entry from the original's `.dynsym`, a label of the unstripped rebuilt ELF, assembled `-L` so `.LC` literals show),
the rest raw.

parkexe.py <original> <start> <end> [<rebuilt.elf>] > body.s

Without the ELF only imports are named: a first pass for a function whose C is not the same size, so the
spliced build has the original's layout and its unstripped link names the rest."""
import argparse
import struct
import subprocess


def loads(d):
    phoff, = struct.unpack_from("<I", d, 0x1C)
    out = []
    dyn = None
    for i in range(struct.unpack_from("<H", d, 0x2C)[0]):
        t, off, va, _, fs, _, _, _ = struct.unpack_from("<8I", d, phoff + 32 * i)
        if t == 1:
            out.append((off, va, fs))
        elif t == 2:
            dyn = va
    return out, dyn


def imports(d):
    segs, dyn = loads(d)

    def v2o(a):
        return next(off + a - va for off, va, fs in segs if va <= a < va + fs)

    tags = {}
    o = v2o(dyn)
    while True:
        t, v = struct.unpack_from("<II", d, o)
        o += 8
        if t == 0:
            break
        tags[t] = v
    strtab, symtab = v2o(tags[5]), v2o(tags[6])
    n = struct.unpack_from("<I", d, v2o(tags[4]) + 4)[0]
    res = {}
    for i in range(1, n):
        nm, value, size, info, _, shndx = struct.unpack_from("<IIIBBH", d, symtab + 16 * i)
        if shndx == 0 and value:
            res[value] = d[strtab + nm:d.index(b"\0", strtab + nm)].decode()
    return res, v2o


def labels(elf):
    out = subprocess.run(["sh4-unknown-linux-gnu-nm", "-n", elf], capture_output=True, text=True).stdout
    res = {}
    for line in out.splitlines():
        p = line.split()
        if len(p) == 3 and p[1] not in "aU":
            a = int(p[0], 16)
            if a not in res or res[a].startswith(".L") and not p[2].startswith(".L") or p[2].startswith(".LC"):
                res[a] = p[2]
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("original")
    ap.add_argument("start", type=lambda s: int(s, 16))
    ap.add_argument("end", type=lambda s: int(s, 16))
    ap.add_argument("elf", nargs="?")
    args = ap.parse_args()
    d = open(args.original, "rb").read()
    imp, v2o = imports(d)
    lab = labels(args.elf) if args.elf else {}
    base = v2o(args.start)
    code = d[base:base + args.end - args.start]
    pool = {}
    for i in range(0, len(code), 2):
        h, = struct.unpack_from("<H", code, i)
        pc = args.start + i
        if h >> 12 == 0xD:
            t = (pc & ~3) + 4 + (h & 0xFF) * 4
            if args.start <= t < args.end:
                pool[t] = 4
        elif h >> 12 == 0x9:
            t = pc + 4 + (h & 0xFF) * 2
            if args.start <= t < args.end:
                pool.setdefault(t, 2)
    i = 0
    while i < len(code):
        a = args.start + i
        if pool.get(a) == 4:
            w, = struct.unpack_from("<I", code, i)
            name = imp.get(w) or lab.get(w)
            print("\t.long\t%s" % name if name else "\t.long 0x%08x" % w)
            i += 4
        else:
            print("\t.short 0x%04x" % struct.unpack_from("<H", code, i))
            i += 2


if __name__ == "__main__":
    main()
