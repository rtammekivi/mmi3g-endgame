#!/usr/bin/env python3
import struct
import sys


def main():
    if len(sys.argv) != 4:
        sys.exit("usage: dsp_patch.py <NvDspCodecs.elf> <patches.txt> <out>")
    d = bytearray(open(sys.argv[1], "rb").read())
    shoff = struct.unpack_from("<I", d, 0x20)[0]
    shnum = struct.unpack_from("<H", d, 0x30)[0]
    start, size = max((struct.unpack_from("<4x4x4x4xII", d, shoff + 40 * i) for i in range(shnum)),
                      key=lambda s: s[1])
    recs = []
    o = start
    while o < start + size:
        a, n = struct.unpack_from("<II", d, o)
        recs.append((a, n, o + 8))
        o += 8 + n
    if o != start + size:
        sys.exit("load records do not fill the payload")
    for line in open(sys.argv[2]):
        f = line.split()
        if not f:
            continue
        addr, old, new = (int(x, 16) for x in f[:3])
        off = next((fo + addr - a for a, n, fo in recs if a <= addr and addr + 4 <= a + n), None)
        if off is None:
            sys.exit("%08x is not in a load record" % addr)
        got = struct.unpack_from("<I", d, off)[0]
        if got != old:
            sys.exit("%08x holds %08x, expected %08x" % (addr, got, old))
        struct.pack_into("<I", d, off, new)
    open(sys.argv[3], "wb").write(d)


main()
