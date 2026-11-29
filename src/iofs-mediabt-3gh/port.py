#!/usr/bin/env python3
"""Give a linked iofs-mediabt the 3G High io-fs-media structure sizes and stream device default."""
import struct
import sys

SIZES = {b"=Sglobals": (0x590, 0x584), b"=Sfsmount": (0x7F8, 0x7F0), b"=Sdevice": (0x40, 0x3C)}
DEVICE = (b"/dev/wms/player1\0\0\0\0", b"/dev/wms/player10\0\0\0")


def main():
    src, dst = sys.argv[1:]
    d = bytearray(open(src, "rb").read())
    shoff, shentsize, shnum = struct.unpack_from("<I", d, 0x20)[0], *struct.unpack_from("<HH", d, 0x2E)
    sections = [struct.unpack_from("<10I", d, shoff + shentsize * i) for i in range(shnum)]

    def offset(addr):
        for s in sections:
            if s[1] == 1 and s[3] <= addr < s[3] + s[5]:
                return addr - s[3] + s[4]
        sys.exit("port.py: %#x is not in a section" % addr)

    def string(addr):
        o = offset(addr)
        return bytes(d[o:d.index(0, o)])

    dynsym = next(s for s in sections if s[1] == 11)
    strtab = sections[dynsym[6]]
    module = None
    for o in range(dynsym[4], dynsym[4] + dynsym[5], 16):
        name, value = struct.unpack_from("<II", d, o)
        if bytes(d[strtab[4] + name:d.index(0, strtab[4] + name)]) == b"iofs_module":
            module = value
    if module is None:
        sys.exit("port.py: no iofs_module")
    table = offset(struct.unpack_from("<I", d, offset(module) + 8)[0])
    left = dict(SIZES)
    while True:
        name, size = struct.unpack_from("<II", d, table)
        if name == 0:
            break
        key = string(name)
        if key in left:
            old, new = left.pop(key)
            if size != old:
                sys.exit("port.py: %s is %#x, not %#x" % (key.decode(), size, old))
            struct.pack_into("<I", d, table + 4, new)
        table += 8
    if left:
        sys.exit("port.py: no %s" % ", ".join(k.decode() for k in left))
    if d.count(DEVICE[0]) != 1:
        sys.exit("port.py: default device string not found once")
    o = d.index(DEVICE[0])
    d[o:o + len(DEVICE[1])] = DEVICE[1]
    open(dst, "wb").write(d)


main()
