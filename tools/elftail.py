#!/usr/bin/env python3
"""Give a stripped link the non-loaded sections (.comment, debug info, symbol tables, usage) of the original file.
The loaded part, the ELF and program headers and the section headers of the loaded sections come from the link."""
import struct
import sys


def headers(d):
    off, = struct.unpack_from("<I", d, 0x20)
    num, strndx = struct.unpack_from("<HH", d, 0x30)
    secs = [struct.unpack_from("<10I", d, off + 40 * i) for i in range(num)]
    tab = secs[strndx][4]
    return off, [(d[tab + s[0]:d.index(b"\0", tab + s[0])].decode(), s) for s in secs]


def main():
    link, original, out = sys.argv[1:4]
    a, b = open(link, "rb").read(), open(original, "rb").read()
    _, mine = headers(a)
    shoff, theirs = headers(b)
    loaded = [s for s in theirs if s[0] == "" or s[1][2] & 3]
    end = max(s[4] + (0 if s[1] == 8 else s[5]) for n, s in mine if s[2] & 2)
    d = bytearray(a[:end] + b[end:])
    d[0x20:0x24] = b[0x20:0x24]
    d[0x30:0x34] = b[0x30:0x34]
    for i, (n, s) in enumerate(loaded):
        m = mine[i]
        if m[0] != n:
            sys.exit("section %d is %s, not %s" % (i, m[0], n))
        struct.pack_into("<9I", d, shoff + 40 * i + 4, *m[1][1:])
    ph, = struct.unpack_from("<I", d, 0x1C)
    for i in range(struct.unpack_from("<H", d, 0x2C)[0]):
        if struct.unpack_from("<I", d, ph + 32 * i)[0] != 1:
            struct.pack_into("<I", d, ph + 32 * i + 12, 0)
    open(out, "wb").write(d)


if __name__ == "__main__":
    main()
