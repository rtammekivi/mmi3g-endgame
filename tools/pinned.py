#!/usr/bin/env python3
"""Changed functions in a firmware executable without moving anything: the stock file keeps every byte at its
address, the changed objects are linked into pages added below the text segment and the stock entry of each
changed function jumps there."""
import argparse
import os
import re
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(__file__))
from objmatch import sections, symbols

ADDR_NAME = re.compile(r"^(?:FUN|d|s|A)_([0-9a-f]{8})$")
PAGE = 0x1000
HEAD = 0x100


def load_pinned(path):
    patch, inplace, syms, words = [], set(), {}, []
    for line in open(path):
        if not line.startswith("#:"):
            continue
        p = line[2:].split()
        if p[0] in ("patch", "patch?"):
            patch.append((p[1], int(p[2], 16) if len(p) > 2 else None))
        elif p[0] == "inplace":
            inplace.add(int(p[1], 16))
        elif p[0] == "sym":
            syms[p[1]] = int(p[2], 16)
        elif p[0] == "word":
            words.append((int(p[1], 16), p[2]))
        else:
            sys.exit("%s: unknown directive %s" % (path, p[0]))
    return patch, inplace, syms, words


def link_table(path):
    table = {}
    for line in open(path):
        p = line.split("#", 1)[0].split()
        if p and p[0] in ("import", "export"):
            table[p[1]] = int(p[2], 16)
    return table


class Elf:
    def __init__(self, d):
        self.d = bytearray(d)
        self.phoff, self.shoff = struct.unpack_from("<II", d, 0x1C)
        self.phnum = struct.unpack_from("<H", d, 0x2C)[0]

    def phdrs(self):
        return [list(struct.unpack_from("<8I", self.d, self.phoff + 32 * i)) for i in range(self.phnum)]

    def offset(self, va, n):
        for t, off, v, _, fs, _, _, _ in self.phdrs():
            if t == 1 and v <= va and va + n <= v + fs:
                return off + va - v
        sys.exit("%08x: not in the file" % va)


def elf_sections(path):
    d = open(path, "rb").read()
    out = {}
    for s in sections(d):
        out[s[0]] = (s[4], s[6], d[s[5]:s[5] + s[6]] if s[2] == 1 else None)
    return d, out


def elf_symbols(d):
    secs = sections(d)
    return {name: value for _, name, value, size, info, shndx in symbols(d, secs) if shndx and name}


def trampoline(at, target):
    if at % 4 == 0:
        return struct.pack("<HHHHI", 0xD001, 0x402B, 0x0009, 0x0009, target)
    return struct.pack("<HHHI", 0xD001, 0x402B, 0x0009, target)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("stock")
    ap.add_argument("out")
    ap.add_argument("--link", required=True, help="link description with import and export lines")
    ap.add_argument("--pinned", required=True, help="object lines and '#:' directives")
    ap.add_argument("--objects", required=True, help="lines: name object text-address [section=address ...]")
    ap.add_argument("--ld", required=True)
    args = ap.parse_args()

    patch, inplace, extra, words = load_pinned(args.pinned)
    table = link_table(args.link)
    table.update(extra)
    stock = Elf(open(args.stock, "rb").read())
    text = next(p for p in stock.phdrs() if p[0] == 1)
    if text[1] != 0 or text[2] % PAGE:
        sys.exit("text segment is not at offset 0 on a page")

    objs = []
    for line in open(args.objects):
        p = line.split()
        if p:
            given = {k: v.split(":") for k, v in (x.split("=") for x in p[3:])}
            limits = {k: int(v[1], 16) for k, v in given.items() if len(v) > 1}
            objs.append((p[1], int(p[2], 16), {k: int(v[0], 16) for k, v in given.items()}, limits))

    defined, undefined = set(), set()
    fixed, body, bss, newdata = [], [], [], []
    for path, addr, given, limits in objs:
        o = open(path, "rb").read()
        secs = sections(o)
        for _, name, value, size, info, shndx in symbols(o, secs):
            if not name:
                continue
            if shndx == 0:
                undefined.add(name)
            elif info >> 4:
                defined.add(name)
        for s in secs:
            name, typ, flags, size = s[0], s[2], s[3], s[6]
            if not flags & 2 or not size or name == ".eh_frame":
                continue
            if name in given:
                if typ == 8 and size > limits.get(name, 0):
                    sys.exit("%s: %s is %d bytes, stock has %d (section=address:size)" % (path, name, size, limits.get(name, 0)))
                fixed.append((path, name, given[name], typ == 1))
            elif flags & 4 and addr in inplace:
                fixed.append((path, name, addr, True))
            elif flags & 4 or not flags & 1 or name == ".gcc_except_table":
                body.append((path, name))
            elif typ == 8:
                bss.append((path, name))
            elif name == ".newdata":
                newdata.append((path, name))
            else:
                sys.exit("%s: writable section %s needs its stock address" % (path, name))
    missing = []
    assigns = []
    for name in sorted(undefined - defined):
        m = ADDR_NAME.match(name)
        if name in table:
            assigns.append((name, table[name]))
        elif m:
            assigns.append((name, int(m.group(1), 16)))
        else:
            missing.append(name)
    if missing:
        sys.exit("undefined, add '#: sym <name> <addr>': " + " ".join(missing))

    data = [p for p in stock.phdrs() if p[0] == 1][-1]
    bss_base = (data[2] + data[5] + 7) & ~7

    script, linked = (os.path.join(os.path.dirname(args.out), "pinned" + end) for end in (".ld", ".elf"))

    def link(base):
        with open(script, "w") as f:
            f.write("".join("%s = 0x%08x;\n" % a for a in assigns))
            f.write("SECTIONS {\n")
            for i, (path, name, at, _) in enumerate(fixed):
                f.write("  .fixed%d 0x%08x : { %s(%s) }\n" % (i, at, path, name))
            if bss:
                f.write("  .newbss 0x%08x (NOLOAD) : {\n" % bss_base)
                for path, name in bss:
                    f.write("    %s(%s)\n" % (path, name))
                f.write("  }\n")
            if newdata:
                f.write("  .newdata %s : {\n" % ("ALIGN(8)" if bss else "0x%08x" % bss_base))
                for path, name in newdata:
                    f.write("    %s(%s)\n" % (path, name))
                f.write("  }\n")
            f.write("  .patch 0x%08x : {\n" % base)
            for want in (4, 0):
                for path, name in body:
                    if (4 if name.startswith((".text", ".gnu.linkonce.t")) else 0) == want:
                        f.write("    %s(%s)\n" % (path, name))
            f.write("  }\n  /DISCARD/ : { *(*) }\n}\n")
        subprocess.check_call([args.ld, "-EL", "-m", "shlelf_nto", "-e", "0", "-T", script, "-o", linked]
                              + [o[0] for o in objs])
        return elf_sections(linked)

    _, secs = link(0x07000000)
    size = secs[".patch"][1] if ".patch" in secs else 0
    pages = (HEAD + size + PAGE - 1) // PAGE if size else 0
    shift = pages * PAGE
    base = text[2] - shift
    d, secs = link(base + HEAD)
    syms = elf_symbols(d)
    if size and secs[".patch"][1] > shift - HEAD:
        sys.exit("patch region grew between links")

    image = bytearray(stock.d)
    changed = []

    def write(va, data, what):
        off = stock.offset(va, len(data))
        if image[off:off + len(data)] != data:
            n = sum(1 for a, b in zip(image[off:off + len(data)], data) if a != b)
            changed.append("%08x %5d bytes, %5d differ  %s" % (va, len(data), n, what))
        image[off:off + len(data)] = data

    for i, (path, name, at, progbits) in enumerate(fixed):
        if not progbits:
            continue
        addr, n, blob = secs[".fixed%d" % i]
        if name.startswith((".text", ".gnu.linkonce.t")):
            write(at, blob, "%s %s in place" % (os.path.basename(path), name))
        elif bytes(image[stock.offset(at, n):][:n]) != blob:
            sys.exit("%s: %s differs from the stock bytes at %08x: drop its address to move it" % (path, name, at))
    for name, at in patch:
        if name not in syms:
            sys.exit("patch %s: not defined" % name)
        if at is None:
            m = ADDR_NAME.match(name)
            at = int(m.group(1), 16) if m else table.get(name)
        if at is None:
            sys.exit("patch %s: no stock address" % name)
        if not base + HEAD <= syms[name] < text[2]:
            sys.exit("patch %s: not in the patch region" % name)
        write(at, trampoline(at, syms[name]), "jump to %s at %08x" % (name, syms[name]))
    for at, value in words:
        v = syms[value] if value in syms else table[value] if value in table else int(value, 16)
        write(at, struct.pack("<I", v), "word %s" % value)

    if ".newbss" in secs:
        end = secs[".newbss"][0] + secs[".newbss"][1]
        img = Elf(image)
        for i, p in enumerate(img.phdrs()):
            if p == data:
                p[5] = end - p[2]
                struct.pack_into("<8I", image, img.phoff + 32 * i, *p)
                changed.append("%08x %5d bytes of new .bss after the data segment" % (bss_base, end - bss_base))
    if ".newdata" in secs:
        at, n, blob = secs[".newdata"]
        img = Elf(image)
        cut = data[1] + data[4]
        grow = at + n - data[2] - data[4]
        for i, p in enumerate(img.phdrs()):
            if p[:4] == data[:4]:
                p[4] += grow
                p[5] = max(p[5], p[4])
            elif p[0] != 0 and p[1] >= cut:
                p[1] += grow
            struct.pack_into("<8I", image, img.phoff + 32 * i, *p)
        if img.shoff:
            for i in range(struct.unpack_from("<H", image, 0x30)[0]):
                o = img.shoff + 40 * i + 16
                off = struct.unpack_from("<I", image, o)[0]
                if off >= cut:
                    struct.pack_into("<I", image, o, off + grow)
            if img.shoff >= cut:
                struct.pack_into("<I", image, 0x20, img.shoff + grow)
        image[cut:cut] = bytes(grow - n) + blob
        changed.append("%08x %5d bytes of new initialized data after the .bss" % (at, n))
    if shift:
        head = bytearray(image[:HEAD])
        hdr = Elf(head)
        if hdr.phoff + 32 * hdr.phnum > HEAD:
            sys.exit("program headers do not fit")
        if hdr.shoff:
            struct.pack_into("<I", head, 0x20, hdr.shoff + shift)
        first = True
        for i, p in enumerate(hdr.phdrs()):
            if p[0] == 6:
                if p[3] == p[2]:
                    p[3] -= shift
                p[2] -= shift
            elif p[0] == 1 and first:
                first = False
                p[2] -= shift
                p[4] += shift
                p[5] += shift
            elif p[0] != 0:
                p[1] += shift
            struct.pack_into("<8I", head, hdr.phoff + 32 * i, *p)
        shnum = struct.unpack_from("<H", image, 0x30)[0]
        for i in range(shnum if hdr.shoff else 0):
            at = hdr.shoff + 40 * i + 16
            off = struct.unpack_from("<I", image, at)[0]
            if off:
                struct.pack_into("<I", image, at, off + shift)
        blob = secs[".patch"][2]
        image = head + blob + bytes(shift - HEAD - len(blob)) + image
    open(args.out, "wb").write(image)
    print("%s: %d pages below %08x, %d bytes of new code and strings" % (os.path.basename(args.out), pages, text[2], size))
    for c in changed:
        print("  " + c)


if __name__ == "__main__":
    main()
