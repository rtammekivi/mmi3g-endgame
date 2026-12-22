#!/usr/bin/env python3
"""Lists where mkifs placed each ELF file of an unpacked ifs-root: the image address its PT_LOADs count from
(p_paddr - p_offset of the first PT_LOAD with p_paddr set) and its length in the image.

usage: fw_place.py <unpacked ifs-root dir>  > layout/<fw>.place
"""
import os
import struct
import sys


def place(path):
    with open(path, "rb") as f:
        d = f.read()
    if d[:4] != b"\x7fELF" or d[4] != 1 or d[5] != 1:
        return None
    phoff, = struct.unpack_from("<I", d, 0x1C)
    phentsize, phnum = struct.unpack_from("<HH", d, 0x2A)
    for i in range(phnum):
        p_type, p_offset, _, p_paddr = struct.unpack_from("<4I", d, phoff + phentsize * i)
        if p_type == 1 and p_paddr:
            return p_paddr - p_offset, len(d)
    return None


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__.strip().splitlines()[-1])
    top = sys.argv[1]
    rows = []
    for dirpath, _, names in os.walk(top):
        for n in names:
            p = os.path.join(dirpath, n)
            if os.path.islink(p) or not os.path.isfile(p):
                continue
            r = place(p)
            if r:
                rows.append((os.path.relpath(p, top), *r))
    for rel, paddr, size in sorted(rows):
        print("%s 0x%08x 0x%x" % (rel, paddr, size))


if __name__ == "__main__":
    main()
