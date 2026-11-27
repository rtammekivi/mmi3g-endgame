#!/usr/bin/env python3
import argparse
import re
import struct
import sys

sys.path.insert(0, __import__("os").path.dirname(__file__))
from objmatch import sections, symbols


def segment(d):
    ph = struct.unpack_from("<I", d, 0x1C)[0]
    for i in range(struct.unpack_from("<H", d, 0x2C)[0]):
        t, off, va, _, fs, _, flags, _ = struct.unpack_from("<8I", d, ph + 32 * i)
        if t == 1 and flags & 1:
            return d[off:off + fs], va


def main():
    ap = argparse.ArgumentParser(description="Find where each function of an object sits in the firmware")
    ap.add_argument("binary")
    ap.add_argument("objects", nargs="+")
    args = ap.parse_args()
    text, base = segment(open(args.binary, "rb").read())
    for path in args.objects:
        o = open(path, "rb").read()
        secs = sections(o)
        syms = list(symbols(o, secs))
        relocs = {}
        for s in secs:
            if s[2] == 4:
                for i in range(s[6] // 12):
                    off, info, _ = struct.unpack_from("<IIi", o, s[5] + 12 * i)
                    relocs.setdefault(s[8], []).append((off, info & 0xff))
        for idx, s in enumerate(secs):
            name, _, typ, flags, _, off, size = s[:7]
            if typ != 1 or not flags & 4 or size < 8:
                continue
            fn = [n for _, n, v, sz, info, sh in syms if sh == idx and info & 0xf == 2]
            code = bytearray(o[off:off + size])
            wild = set()
            for roff, rtype in relocs.get(idx, []):
                wild.update(range(roff, min(roff + (4 if rtype in (1, 2) else 2), size)))
            pat = b"".join(b"." if i in wild else re.escape(bytes([code[i]])) for i in range(size))
            hits = [m.start() + base for m in re.finditer(pat, text, re.S) if (m.start() + base) % 2 == 0]
            print("%s %s %d %s" % (path.rsplit("/", 1)[-1], ",".join(fn) or name, size,
                                   " ".join("%08x" % h for h in hits[:4]) or "-"))


if __name__ == "__main__":
    main()
