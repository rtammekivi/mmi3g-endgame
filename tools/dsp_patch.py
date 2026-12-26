#!/usr/bin/env python3
import struct
import sys


def main():
    if len(sys.argv) not in (4, 6):
        sys.exit("usage: dsp_patch.py <NvDspCodecs.elf> <patches.txt> <out> [<block.bin> <address>]")
    d = bytearray(open(sys.argv[1], "rb").read())
    shoff = struct.unpack_from("<I", d, 0x20)[0]
    shnum = struct.unpack_from("<H", d, 0x30)[0]
    start, size, sect = max(((*struct.unpack_from("<4x4x4x4xII", d, shoff + 40 * i), i) for i in range(shnum)),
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
    if len(sys.argv) == 6:
        block = open(sys.argv[4], "rb").read()
        block += bytes(-len(block) % 32)
        addr = int(sys.argv[5], 16)
        for a, n, _ in recs:
            if a < addr + len(block) and addr < a + n:
                sys.exit("%08x overlaps the load record at %08x" % (addr, a))
        rec = struct.pack("<II", addr, len(block)) + block
        end = start + size
        for i in range(shnum):
            at = shoff + 40 * i
            off = struct.unpack_from("<16xI", d, at)[0]
            if i == sect:
                struct.pack_into("<I", d, at + 20, size + len(rec))
            elif off >= end:
                struct.pack_into("<I", d, at + 16, off + len(rec))
        struct.pack_into("<I", d, 0x20, shoff + len(rec))
        d[end:end] = rec
    open(sys.argv[3], "wb").write(d)


main()
