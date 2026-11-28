#!/usr/bin/env python3
"""Write the bytes of an object symbol of an ELF file (by .symtab) as a C initializer list."""
import struct
import sys


def main():
    if len(sys.argv) != 4:
        sys.exit("usage: symbytes.py <elf> <symbol> <out.inc>")
    path, name, out = sys.argv[1:]
    d = open(path, "rb").read()
    shoff, = struct.unpack_from("<I", d, 0x20)
    shnum, = struct.unpack_from("<H", d, 0x30)
    sh = [struct.unpack_from("<10I", d, shoff + 40 * i) for i in range(shnum)]
    for s in sh:
        if s[1] != 2:
            continue
        strtab = sh[s[6]]
        for i in range(s[5] // 16):
            n, v, size, info, _, shndx = struct.unpack_from("<IIIBBH", d, s[4] + 16 * i)
            start = strtab[4] + n
            if d[start:d.index(b"\0", start)].decode() != name or info & 15 != 1:
                continue
            sec = sh[shndx]
            blob = d[sec[4] + v - sec[3]:sec[4] + v - sec[3] + size]
            with open(out, "w") as f:
                for k in range(0, len(blob), 16):
                    f.write("".join("0x%02x," % b for b in blob[k:k + 16]) + "\n")
            return
    sys.exit("%s: no object %s" % (path, name))


main()
