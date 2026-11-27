#!/usr/bin/env python3
"""Write an assembly link stub for a QNX shared library from its dynamic symbol table.

Works on mkifs-stripped images (no section headers): the table is found through PT_DYNAMIC.
Defined symbols keep their type, binding and size; undefined ones are referenced so they stay undefined
in the stub's own dynamic symbol table, as in the original. --sizes-from takes symbol sizes from the undefined
entries of a program linked against the library, which record the sizes in the SDK's link-time copy.
--version-script writes the library's symbol versions (DT_VERDEF/DT_VERSYM) as an ld version script for the stub link.
--bss puts objects that lie in a PT_LOAD's bss into .bss, so a program's common of the same name is not resolved to them.
"""
import struct
import sys

LINKER = {"_DYNAMIC", "_GLOBAL_OFFSET_TABLE_", "_btext", "_edata", "_end", "__bss_start"}


def dynsyms(d):
    phoff, = struct.unpack_from("<I", d, 0x1C)
    phnum, = struct.unpack_from("<H", d, 0x2C)
    loads, dyn = [], None
    for i in range(phnum):
        t, off, va, _, fs, _, _, _ = struct.unpack_from("<8I", d, phoff + 32 * i)
        if t == 1:
            loads.append((va, off, fs))
        elif t == 2:
            dyn = (va, fs)

    def at(va):
        for base, off, fs in loads:
            if base <= va < base + fs:
                return off + va - base
        raise ValueError(hex(va))

    tags = {}
    for i in range(0, dyn[1], 8):
        tag, val = struct.unpack_from("<II", d, at(dyn[0]) + i)
        if tag == 0:
            break
        tags.setdefault(tag, val)
    strtab, symtab, hashtab = at(tags[5]), at(tags[6]), at(tags[4])
    nsyms, = struct.unpack_from("<I", d, hashtab + 4)

    def string(o):
        return d[strtab + o:d.index(b"\0", strtab + o)].decode()

    syms = [(string(n), v, size, info, shndx) for n, v, size, info, _, shndx in
            (struct.unpack_from("<IIIBBH", d, symtab + 16 * i) for i in range(1, nsyms))]
    versions = {}
    if 0x6FFFFFFC in tags and 0x6FFFFFF0 in tags:
        names = {}
        off = at(tags[0x6FFFFFFC])
        while True:
            _, flags, index, _, _, aux, nxt = struct.unpack_from("<HHHHIII", d, off)
            if not flags & 1:
                names[index] = string(struct.unpack_from("<I", d, off + aux)[0])
            if not nxt:
                break
            off += nxt
        versym = at(tags[0x6FFFFFF0])
        for i, sym in enumerate(syms, 1):
            index = struct.unpack_from("<H", d, versym + 2 * i)[0] & 0x7FFF
            if sym[4] != 0 and index in names:
                versions.setdefault(names[index], []).append(sym[0])
    return string(tags[14]) if 14 in tags else None, syms, versions


def main():
    args = sys.argv[1:]
    sizes = {}
    if args[0] == "--sizes-from":
        _, imports, _ = dynsyms(open(args[1], "rb").read())
        sizes = {name: size for name, _, size, _, shndx in imports if shndx == 0 and size}
        args = args[2:]
    script = None
    if args[0] == "--version-script":
        script = args[1]
        args = args[2:]
    bss = []
    if args[0] == "--bss":
        args = args[1:]
        bss = None
    path, out = args
    d = open(path, "rb").read()
    soname, syms, versions = dynsyms(d)
    if bss is None:
        phoff, = struct.unpack_from("<I", d, 0x1C)
        phnum, = struct.unpack_from("<H", d, 0x2C)
        bss = [(va + fs, va + ms) for t, _, va, _, fs, ms, _, _ in
               (struct.unpack_from("<8I", d, phoff + 32 * i) for i in range(phnum)) if t == 1 and ms > fs]
    if script:
        with open(script, "w") as f:
            for name, members in versions.items():
                f.write("%s {\n\tglobal:\n%s};\n" % (name, "".join("\t\t%s;\n" % m for m in members)))
    lines = []
    for name, value, size, info, shndx in syms:
        size = sizes.get(name, size)
        bind, typ = info >> 4, info & 15
        if typ == 3 or not name or name in LINKER:
            continue
        if shndx == 0:
            if bind == 2:
                lines.append("\t.weak %s" % name)
            lines += ["\t.data", "\t.long %s" % name]
            continue
        if shndx == 0xFFF1:
            lines += ["\t.global %s" % name, "\t.set %s, %#x" % (name, value)]
            continue
        sect = ".text" if typ == 2 else ".section .bss" if any(lo <= value < hi for lo, hi in bss) else ".data"
        lines += ["\t%s" % sect,
                  "\t.%s %s" % ("weak" if bind == 2 else "global", name),
                  "\t.type %s, @%s" % (name, {0: "notype", 1: "object", 2: "function"}.get(typ, "notype")),
                  "\t.size %s, %d" % (name, size),
                  "%s:" % name]
        if size:
            lines.append("\t.skip %d" % size)
    with open(out, "w") as f:
        f.write("\n".join(lines) + "\n")
    print(soname)


if __name__ == "__main__":
    main()
