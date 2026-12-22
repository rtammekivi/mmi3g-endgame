#!/usr/bin/env python3
"""Place compiled objects at their .text addresses without reading the firmware: like cobj.py, but references
resolve by name (FUN_/d_/s_ addresses, the link description's imports and exports, other objects' globals) and
data sections take their addresses from the list."""
import argparse
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(__file__))
from objmatch import sections, symbols

ADDR_NAME = re.compile(r"^(?:FUN|d|s|A)_([0-9a-f]{8})$")


def layout(o, text, given):
    secs = sections(o)
    placed = {}
    cur = text
    for s in secs:
        if s[2] == 1 and s[3] & 4 and s[6]:
            align = max(s[9], 1)
            cur = (cur + align - 1) // align * align
            placed[s[0]] = cur
            cur += s[6]
    placed.update(given)
    return secs, placed


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("link", help="link description with import and export lines")
    ap.add_argument("objects", help="lines: name object text-address [section=address ...]")
    ap.add_argument("outdir")
    ap.add_argument("--real", help="names the real objects define, one per line: resolved by the final link")
    args = ap.parse_args()
    real = set(open(args.real).read().split()) if args.real else set()
    table = {}
    outsecs = set()
    for line in open(args.link):
        p = line.split("#", 1)[0].split()
        if p and p[0] in ("import", "export"):
            table[p[1]] = int(p[2], 16)
        elif p and p[0] == "section":
            outsecs.add(p[1])
    objs = []
    for line in open(args.objects):
        p = line.split()
        if not p:
            continue
        given = {k: int(v, 16) for k, v in (x.split("=") for x in p[3:])}
        o = open(p[1], "rb").read()
        secs, placed = layout(o, int(p[2], 16), given)
        objs.append((p[0], p[1], o, secs, placed))
        for _, name, value, size, info, shndx in symbols(o, secs):
            if info >> 4 in (1, 2) and 0 < shndx < len(secs) and secs[shndx][0] in placed:
                table.setdefault(name, placed[secs[shndx][0]] + value)
    for name, path, o, secs, placed in objs:
        syms = list(symbols(o, secs))
        extern = {}
        missing = set()
        for s in secs:
            if s[2] != 4 or secs[s[8]][0] not in placed or not secs[s[8]][3] & 2:
                continue
            for i in range(s[6] // 12):
                off, info, addend = struct.unpack_from("<IIi", o, s[5] + 12 * i)
                _, sname, value, size, sinfo, shndx = syms[info >> 8]
                if info & 0xff != 1 and not (shndx == 0 and ADDR_NAME.match(sname)):
                    continue
                if shndx == 0 and sname in real and sname not in table:
                    continue
                if shndx == 0:
                    m = ADDR_NAME.match(sname)
                    addr = table.get(sname, int(m.group(1), 16) if m else None)
                    if addr is None:
                        sys.exit("%s: no address for %s" % (path, sname))
                    extern[sname] = addr
                elif shndx < len(secs) and secs[shndx][0] not in placed:
                    missing.add(secs[shndx][0])
        unplaced = {s[0] for s in secs if s[2] in (1, 8) and s[3] & 2 and s[6] and s[0] not in placed} | missing
        if unplaced:
            sys.exit("%s: give an address for %s (section=address after the source in the cobjects list)"
                     % (path, " ".join(sorted(unplaced))))
        spans = {}
        for sec, addr in placed.items():
            size = next(s[6] for s in secs if s[0] == sec)
            lo = re.match(r"\.gnu\.linkonce\.([trdb])\.", sec)
            out = {"t": ".text", "r": ".rodata", "d": ".data", "b": ".bss"}[lo.group(1)] if lo else "." + sec.split(".")[1]
            if not lo and sec.startswith(".data.rel.ro") and ".data.rel.ro" in outsecs:
                out = ".data.rel.ro"
            a, b = spans.get(out, (addr, addr + size))
            spans[out] = (min(a, addr), max(b, addr + size))
        with open(os.path.join(args.outdir, name + ".place"), "w") as f:
            base = os.path.basename(path)
            for sec, addr in sorted(placed.items(), key=lambda x: x[1]):
                f.write("place %s %s %08x\n" % (base, sec, addr))
            for sname, addr in sorted(extern.items()):
                f.write("extern %s %08x\n" % (sname, addr))
            f.write("object %s %s\n" % (name, " ".join("%s %08x %08x" % (k, a, b) for k, (a, b) in sorted(spans.items()))))


if __name__ == "__main__":
    main()
