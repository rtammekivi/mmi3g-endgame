#!/usr/bin/env python3
"""Place an object group built with -ffunction-sections -fdata-sections the way ld --gc-sections lays it out: the
sections reachable from the roots, object by object in link order and section-table order within each, from the
given start address of each output section. Prints `object section address` placement lines and the group's
`object` line, and checks every placed section's bytes (relocated words skipped) against the firmware."""
import argparse
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(__file__))
from objmatch import sections, symbols, v2o

OUTPUT = (".text", ".rodata", ".data", ".bss")


def output_of(name):
    for out in OUTPUT:
        if name == out or name.startswith(out + "."):
            return out
    if name.startswith(".data.rel"):
        return ".data"
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("binary")
    ap.add_argument("name", help="group name for the object line")
    ap.add_argument("objects", nargs="+")
    ap.add_argument("--start", action="append", default=[], help="section=address (hex) where the group's part begins")
    ap.add_argument("--root", action="append", default=[], help="function names the rest of the program references")
    args = ap.parse_args()
    d = open(args.binary, "rb").read()
    start = {k: int(v, 16) for k, v in (s.split("=") for s in args.start)}
    objs = []
    for path in args.objects:
        o = open(path, "rb").read()
        secs = sections(o)
        syms = list(symbols(o, secs))
        relocs = {}
        for i, s in enumerate(secs):
            if s[2] == 4:
                for k in range(s[6] // 12):
                    off, info, _ = struct.unpack_from("<IIi", o, s[5] + 12 * k)
                    relocs.setdefault(s[8], []).append((off, info >> 8, info & 0xFF))
        objs.append((path, o, secs, syms, relocs))
    globals_ = {}
    for oi, (path, o, secs, syms, relocs) in enumerate(objs):
        for _, name, value, size, info, shndx in syms:
            if info >> 4 in (1, 2) and 0 < shndx < len(secs):
                globals_[name] = (oi, shndx)
    keep = set()
    work = [globals_[r] for r in args.root if r in globals_]
    missing = [r for r in args.root if r not in globals_]
    if missing:
        sys.exit("roots not defined in the group: %s" % " ".join(missing))
    while work:
        oi, si = work.pop()
        if (oi, si) in keep:
            continue
        keep.add((oi, si))
        path, o, secs, syms, relocs = objs[oi]
        for off, symi, typ in relocs.get(si, []):
            _, name, value, size, info, shndx = syms[symi]
            if shndx == 0:
                if name in globals_:
                    work.append(globals_[name])
            elif shndx < len(secs) and secs[shndx][3] & 2:
                work.append((oi, shndx))
    cur = dict(start)
    place = {}
    spans = {}
    bad = 0
    for out in OUTPUT:
        if out not in cur:
            continue
        lo = cur[out]
        for oi, (path, o, secs, syms, relocs) in enumerate(objs):
            for si, s in enumerate(secs):
                if (oi, si) not in keep or output_of(s[0]) != out or not s[3] & 2:
                    continue
                align = max(s[9], 1)
                a = (cur[out] + align - 1) // align * align
                place[(oi, si)] = a
                cur[out] = a + s[6]
                if s[2] == 8 or not start[out]:
                    continue
                skip = set()
                for off, _, typ in relocs.get(si, []):
                    skip.update(range(off, off + 4))
                fw = d[v2o(d, a):v2o(d, a) + s[6]]
                body = o[s[5]:s[5] + s[6]]
                diff = [i for i in range(s[6]) if i not in skip and fw[i] != body[i]]
                if diff:
                    bad += 1
                    print("# %s %s at %08x: %d bytes differ, first at +%#x" % (os.path.basename(path), s[0], a, len(diff),
                                                                              diff[0]), file=sys.stderr)
        spans[out] = (lo, cur[out])
    for (oi, si), a in sorted(place.items()):
        print("%s %s %08x" % (os.path.basename(objs[oi][0]), objs[oi][2][si][0], a))
    print("object %s %s" % (args.name, " ".join("%s %08x %08x" % (k, a, b) for k, (a, b) in spans.items())))
    print("# %d sections placed, %d differ" % (len(place), bad), file=sys.stderr)


if __name__ == "__main__":
    main()
