#!/usr/bin/env python3
"""Bind the __lit_ literals of split function objects (splitfuncs.py --lits) to the firmware copies they read: the
pool word at the same offset of the firmware function gives the address, and the literal's bytes must be there.
Prints 'object --redefine-sym=__lit_x=s_xxxxxxxx ...' lines for objcopy."""
import re
import struct
import sys
import os

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from objmatch import sections, symbols, v2o


def literal(o):
    secs = sections(o)
    out = {}
    syms = sorted((v, n, shndx) for _, n, v, _, _, shndx in symbols(o, secs) if n.startswith("__lit_"))
    for i, (v, n, shndx) in enumerate(syms):
        sec = secs[shndx]
        end = sec[6]
        for v2, _, sh2 in syms[i + 1:]:
            if sh2 == shndx and v2 > v:
                end = v2
                break
        data = o[sec[5] + v:sec[5] + end]
        out[n] = data[:data.index(b"\0") + 1] if b"\0" in data else data
    return out


def main():
    fw = open(sys.argv[1], "rb").read()
    lits = {}
    for path in sys.argv[2:]:
        if path.endswith(".lits.o"):
            lits.update(literal(open(path, "rb").read()))
    bad = False
    for path in sys.argv[2:]:
        if path.endswith(".lits.o"):
            continue
        o = open(path, "rb").read()
        secs = sections(o)
        syms = list(symbols(o, secs))
        bind = {}
        for i, s in enumerate(secs):
            m = re.match(r"\.text\.FUN_([0-9a-f]{8})$", s[0])
            if not m:
                continue
            base = int(m.group(1), 16)
            for r in secs:
                if r[2] != 4 or r[8] != i:
                    continue
                for k in range(r[6] // 12):
                    off, info, add = struct.unpack_from("<IIi", o, r[5] + 12 * k)
                    name = syms[info >> 8][1]
                    if not name.startswith("__lit_"):
                        continue
                    add += struct.unpack_from("<i", o, s[5] + off)[0]
                    a = struct.unpack_from("<I", fw, v2o(fw, base + off))[0] - add
                    want = lits.get(name)
                    if want is None or fw[v2o(fw, a):v2o(fw, a) + len(want)] != want:
                        sys.stderr.write("%s: %s does not match the firmware at %08x\n" % (path, name, a))
                        bad = True
                    if bind.setdefault(name, a) != a:
                        sys.stderr.write("%s: %s used for %08x and %08x\n" % (path, name, bind[name], a))
                        bad = True
        if bind:
            print(path, " ".join("--redefine-sym=%s=s_%08x" % (n, a) for n, a in sorted(bind.items())))
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
