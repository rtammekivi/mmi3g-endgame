#!/usr/bin/env python3
import re
import struct
import sys


def main():
    if len(sys.argv) != 5:
        sys.exit("usage: pool.py <binary> <gendir> <start> <end>")
    d = open(sys.argv[1], "rb").read()
    gendir, start, end = sys.argv[2], int(sys.argv[3], 16), int(sys.argv[4], 16)
    ph, n = struct.unpack_from("<I", d, 0x1C)[0], struct.unpack_from("<H", d, 0x2C)[0]
    segs = [struct.unpack_from("<8I", d, ph + 32 * i) for i in range(n)]

    def v2o(a):
        for t, off, va, _, fs, _, _, _ in segs:
            if t == 1 and va <= a < va + fs:
                return off + a - va

    names = {}
    for line in open(gendir + "/layout.txt"):
        p = line.split()
        if p[0] == "slot":
            names[int(p[2], 16)] = p[4]
        elif p[0] == "region" and p[4] == "str":
            names[int(p[2], 16)] = "s_%s" % p[2].rjust(8, "0")
    for a in range(start, end, 2):
        o = v2o(a)
        if o is None:
            continue
        if a % 4 == 0:
            v = struct.unpack_from("<I", d, o)[0]
            nm = names.get(v, "")
            txt = ""
            vo = v2o(v)
            if nm.startswith("s_") and vo is not None:
                txt = d[vo:vo + 60].split(b"\0")[0].decode("latin-1")
            print("%08x  .long %08x  %s %s" % (a, v, nm, repr(txt) if txt else ""))
        else:
            print("%08x  .short %d" % (a, struct.unpack_from("<h", d, o)[0]))


if __name__ == "__main__":
    main()
