#!/usr/bin/env python3
"""Write an assembly link stub for a QNX shared library from its dynamic symbol table.

The library is an ELF file or the text spec `--dump` writes from one (layout/so/<name>). ELF works on mkifs-stripped
images (no section headers): the table is found through PT_DYNAMIC.
Defined symbols keep their type, binding and size; undefined ones are referenced so they stay undefined
in the stub's own dynamic symbol table, as in the original. --sizes-from takes symbol sizes from the undefined
entries of a program linked against the library, which record the sizes in the SDK's link-time copy: the program's
ELF file or the list `--imports` writes from it (layout/<component>.imports).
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


def bss_ranges(d):
    phoff, = struct.unpack_from("<I", d, 0x1C)
    phnum, = struct.unpack_from("<H", d, 0x2C)
    return [(va + fs, va + ms) for t, _, va, _, fs, ms, _, _ in
            (struct.unpack_from("<8I", d, phoff + 32 * i) for i in range(phnum)) if t == 1 and ms > fs]


def load(path):
    d = open(path, "rb").read()
    if d[:4] == b"\x7fELF":
        soname, syms, versions = dynsyms(d)
        return soname, syms, versions, bss_ranges(d)
    soname, syms, versions, bss = None, [], {}, []
    for line in d.decode().splitlines():
        p = line.split()
        if p[0] == "soname":
            soname = p[1]
        elif p[0] == "bss":
            bss.append((int(p[1], 16), int(p[2], 16)))
        else:
            syms.append((p[0], int(p[1], 16), int(p[2]), int(p[3], 16), int(p[4], 16)))
            if len(p) > 5:
                versions.setdefault(p[5], []).append(p[0])
    return soname, syms, versions, bss


def imports(path):
    d = open(path, "rb").read()
    if d[:4] == b"\x7fELF":
        return {name: size for name, _, size, _, shndx in dynsyms(d)[1] if shndx == 0 and size}
    return {name: int(size) for name, size in (line.split() for line in d.decode().splitlines())}


def dump(path):
    soname, syms, versions, bss = load(path)
    version = {m: name for name, members in versions.items() for m in members}
    if soname:
        print("soname", soname)
    for lo, hi in bss:
        print("bss %#x %#x" % (lo, hi))
    for name, value, size, info, shndx in syms:
        if name:
            print(" ".join(["%s %#x %d %#x %#x" % (name, value, size, info, shndx)] + ([version[name]] if name in version else [])))


def main():
    args = sys.argv[1:]
    if args[0] == "--dump":
        return dump(args[1])
    if args[0] == "--imports":
        for name, size in imports(args[1]).items():
            print(name, size)
        return
    sizes = {}
    if args[0] == "--sizes-from":
        sizes = imports(args[1])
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
    soname, syms, versions, ranges = load(path)
    if bss is None:
        bss = ranges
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
