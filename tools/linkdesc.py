#!/usr/bin/env python3
"""Link description (linkasm.py config) of an executable that exports its symbols: the unit section ranges given
on the command line, then every .dynsym entry inside them as an export and every undefined one as an import, in
reverse .dynsym order. ld numbers .dynsym by walking its hash table, newest symbol of a bucket first, so reading
the symbols in that order reproduces the table."""
import argparse
import struct


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("binary")
    ap.add_argument("sections", nargs="+", help="name:start:end (hex) of each output section range the units own")
    ap.add_argument("--line", action="append", default=[], help="line to add after the sections (object ...)")
    ap.add_argument("--late", action="append", default=[], help="export first seen where it is defined")
    args = ap.parse_args()
    d = open(args.binary, "rb").read()
    phoff = struct.unpack_from("<I", d, 0x1C)[0]
    loads = []
    for i in range(struct.unpack_from("<H", d, 0x2C)[0]):
        t, off, va, _, fs, _, _, _ = struct.unpack_from("<8I", d, phoff + 32 * i)
        if t == 1:
            loads.append((off, va, fs))
        elif t == 2:
            dynamic = va

    def v2o(a):
        return next(off + a - va for off, va, fs in loads if va <= a < va + fs)

    tags = {}
    o = v2o(dynamic)
    while True:
        t, v = struct.unpack_from("<II", d, o)
        o += 8
        if t == 0:
            break
        tags[t] = v
    strtab, symtab = v2o(tags[5]), v2o(tags[6])
    nsyms = struct.unpack_from("<I", d, v2o(tags[4]) + 4)[0]
    copies = set()
    for i in range(tags.get(8, 0) // 12):
        off, info, _ = struct.unpack_from("<IIi", d, v2o(tags[7]) + 12 * i)
        if info & 0xFF == 162:
            copies.add(off)
    secs = []
    for s in args.sections:
        name, a, b = s.split(":")
        secs.append((name, int(a, 16), int(b, 16)))
    print("# %s link: unit section ranges, then the symbols it exports and imports, newest .dynsym entry last."
          % args.binary.rsplit("/", 1)[-1])
    for name, a, b in secs:
        print("section %s %08x %08x" % (name, a, b))
    for line in args.line:
        print(line)
    print("hashorder")
    kinds = {0: "notype", 1: "object", 2: "function"}
    for i in range(nsyms - 1, 0, -1):
        nm, value, size, info, _, shndx = struct.unpack_from("<IIIBBH", d, symtab + 16 * i)
        name = d[strtab + nm:d.index(b"\0", strtab + nm)].decode()
        if shndx == 0 or value in copies:
            print("import %s %08x%s%s" % (name, value, " weak" if info >> 4 == 2 else "",
                                          " size=%d" % size if value in copies and size > 4 else ""))
        elif shndx != 0xFFF1 and any(a <= value < b for _, a, b in secs):
            print("export %s %08x %s %d%s%s" % (name, value, kinds[info & 15], size, " weak" if info >> 4 == 2 else "",
                                                " late" if name in args.late else ""))
        else:
            print("# linker %s %08x" % (name, value))


if __name__ == "__main__":
    main()
