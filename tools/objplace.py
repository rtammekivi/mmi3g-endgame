#!/usr/bin/env python3
import argparse
import collections
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(__file__))
from objmatch import sections, symbols, v2o


def main():
    ap = argparse.ArgumentParser(description="Find the firmware address of each data section of placed objects")
    ap.add_argument("binary")
    ap.add_argument("map", help="objmatch --map output")
    args = ap.parse_args()
    d = open(args.binary, "rb").read()
    placed = collections.defaultdict(dict)
    for line in open(args.map):
        obj, sec, addr, size, same = line.split()
        if same == "1":
            placed[obj][sec] = int(addr, 16)
    for obj, secmap in placed.items():
        o = open(obj, "rb").read()
        secs = sections(o)
        syms = list(symbols(o, secs))
        bases = collections.defaultdict(collections.Counter)
        for s in secs:
            if s[2] != 4 or secs[s[8]][0] not in secmap:
                continue
            at = secmap[secs[s[8]][0]]
            code_off = secs[s[8]][5]
            for i in range(s[6] // 12):
                off, info, addend = struct.unpack_from("<IIi", o, s[5] + 12 * i)
                if info & 0xff != 1:
                    continue
                _, name, value, size, sinfo, shndx = syms[info >> 8]
                if shndx == 0 or shndx >= len(secs):
                    continue
                target = secs[shndx][0]
                if target.startswith(".text"):
                    continue
                word = struct.unpack_from("<I", d, v2o(d, at + off))[0]
                addend += struct.unpack_from("<i", o, code_off + off)[0]
                bases[target][word - value - addend] += 1
        for target, c in sorted(bases.items()):
            (base, n), = c.most_common(1)
            other = sum(c.values()) - n
            print("%s %s %08x %d%s" % (os.path.basename(obj), target, base, n, "" if not other else " (%d disagree)" % other))


if __name__ == "__main__":
    main()
