#!/usr/bin/env python3
"""Section headers for a mkifs-stripped shared library, so ld links against its own dynamic tables."""
import argparse
import struct
import sys

sys.path.insert(0, __import__("os").path.dirname(__file__))
from sostub import dynsyms

SHT_PROGBITS, SHT_STRTAB, SHT_HASH, SHT_DYNAMIC, SHT_NOBITS, SHT_DYNSYM = 1, 3, 5, 6, 8, 11
SHT_VERDEF, SHT_VERNEED, SHT_VERSYM = 0x6FFFFFFD, 0x6FFFFFFE, 0x6FFFFFFF


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--sizes-from")
    ap.add_argument("--undefine-from")
    ap.add_argument("--drop", default="")
    ap.add_argument("input")
    ap.add_argument("output")
    args = ap.parse_args()
    d = bytearray(open(args.input, "rb").read())
    phoff = struct.unpack_from("<I", d, 0x1C)[0]
    phs = [struct.unpack_from("<8I", d, phoff + 32 * i) for i in range(struct.unpack_from("<H", d, 0x2C)[0])]
    loads = [p for p in phs if p[0] == 1]
    dyn = next(p for p in phs if p[0] == 2)

    def off(va):
        for t, o, v, _, fs, ms, _, _ in loads:
            if v <= va < v + max(fs, 1):
                return o + va - v
        raise ValueError(hex(va))

    tags = {}
    for i in range(0, dyn[4], 8):
        t, v = struct.unpack_from("<II", d, dyn[1] + i)
        if t == 0:
            break
        tags.setdefault(t, v)
    nsyms = struct.unpack_from("<I", d, off(tags[4]) + 4)[0]
    symtab = off(tags[6])

    if args.sizes_from:
        _, imports, _ = dynsyms(open(args.sizes_from, "rb").read())
        sizes = {n: s for n, _, s, _, shndx in imports if shndx == 0 and s}
        strtab = off(tags[5])
        for i in range(1, nsyms):
            nm, val, size, info, other, shndx = struct.unpack_from("<IIIBBH", d, symtab + 16 * i)
            name = d[strtab + nm:d.index(b"\0", strtab + nm)].decode()
            if shndx != 0 and name in sizes and sizes[name] != size:
                struct.pack_into("<I", d, symtab + 16 * i + 8, sizes[name])

    if args.undefine_from:
        _, defs, _ = dynsyms(open(args.undefine_from, "rb").read())
        other = {n for n, _, _, _, shndx in defs if shndx != 0}
        strtab = off(tags[5])
        for i in range(1, nsyms):
            nm = struct.unpack_from("<I", d, symtab + 16 * i)[0]
            if d[strtab + nm:d.index(b"\0", strtab + nm)].decode() in other:
                struct.pack_into("<I", d, symtab + 16 * i + 4, 0)
                struct.pack_into("<H", d, symtab + 16 * i + 14, 0)

    drop = set(filter(None, args.drop.split(",")))
    if drop:
        strtab = off(tags[5])
        for i in range(1, nsyms):
            nm = struct.unpack_from("<I", d, symtab + 16 * i)[0]
            if d[strtab + nm:d.index(b"\0", strtab + nm)].decode() in drop:
                d[symtab + 16 * i + 12] &= 0x0F

    def chain_size(start, count, head_fmt, aux_count_at, aux_off_at, next_at, aux_next_at):
        end, o = 0, start
        for _ in range(count):
            cnt = struct.unpack_from("<H", d, o + aux_count_at)[0]
            a = o + struct.unpack_from("<I", d, o + aux_off_at)[0]
            end = max(end, o + head_fmt)
            for _ in range(cnt):
                end = max(end, a + (8 if aux_next_at == 4 else 16))
                n = struct.unpack_from("<I", d, a + aux_next_at)[0]
                if not n:
                    break
                a += n
            n = struct.unpack_from("<I", d, o + next_at)[0]
            if not n:
                break
            o += n
        return end - start

    vd_size = chain_size(off(tags[0x6FFFFFFC]), tags.get(0x6FFFFFFD, 0), 20, 4, 12, 16, 4) if 0x6FFFFFFC in tags else 0
    vn_size = chain_size(off(tags[0x6FFFFFFE]), tags.get(0x6FFFFFFF, 0), 16, 2, 8, 12, 12) if 0x6FFFFFFE in tags else 0

    shndx_used = set()
    for i in range(1, nsyms):
        shndx = struct.unpack_from("<H", d, symtab + 16 * i + 14)[0]
        if 0 < shndx < 0xFF00:
            shndx_used.add(shndx)
    maxidx = max(shndx_used) if shndx_used else 0

    names = bytearray(b"\0")

    def name(s):
        if s == "":
            return 0
        k = len(names)
        names.extend(s.encode() + b"\0")
        return k

    secs = [(0, 0, 0, 0, 0, 0, 0, 0, 0, 0)]
    text, data = loads[0], loads[-1]
    for idx in range(1, maxidx + 1):
        seg = text if idx < maxidx else data
        secs.append((name(".s%d" % idx), SHT_PROGBITS, 2 | (4 if seg is text else 1), seg[2], seg[1],
                     seg[4], 0, 0, 4, 0))
    dynstr = len(secs) + 1
    dynsym_idx = len(secs)
    first_global = next((i for i in range(1, nsyms) if d[symtab + 16 * i + 12] >> 4 != 0), nsyms)
    secs.append((name(".dynsym"), SHT_DYNSYM, 2, tags[6], off(tags[6]), nsyms * 16, dynstr, first_global, 4, 16))
    secs.append((name(".dynstr"), SHT_STRTAB, 2, tags[5], off(tags[5]), tags[10], 0, 0, 1, 0))
    secs.append((name(".hash"), SHT_HASH, 2, tags[4], off(tags[4]), 4 * (2 + nsyms + struct.unpack_from("<I", d, off(tags[4]))[0]), dynsym_idx, 0, 4, 4))
    if 0x6FFFFFF0 in tags:
        secs.append((name(".gnu.version"), SHT_VERSYM, 2, tags[0x6FFFFFF0], off(tags[0x6FFFFFF0]), 2 * nsyms, dynsym_idx, 0, 2, 2))
    if 0x6FFFFFFC in tags:
        secs.append((name(".gnu.version_d"), SHT_VERDEF, 2, tags[0x6FFFFFFC], off(tags[0x6FFFFFFC]), vd_size, dynstr, tags.get(0x6FFFFFFD, 0), 4, 0))
    if 0x6FFFFFFE in tags:
        secs.append((name(".gnu.version_r"), SHT_VERNEED, 2, tags[0x6FFFFFFE], off(tags[0x6FFFFFFE]), vn_size, dynstr, tags.get(0x6FFFFFFF, 0), 4, 0))
    secs.append((name(".dynamic"), SHT_DYNAMIC, 3, dyn[2], dyn[1], dyn[4], dynstr, 0, 4, 8))
    shstr = len(secs)
    secs.append((name(".shstrtab"), SHT_STRTAB, 0, 0, 0, 0, 0, 0, 1, 0))

    while len(d) % 4:
        d.append(0)
    stroff = len(d)
    d.extend(names)
    secs[shstr] = secs[shstr][:4] + (stroff, len(names)) + secs[shstr][6:]
    while len(d) % 4:
        d.append(0)
    shoff = len(d)
    for s in secs:
        d.extend(struct.pack("<10I", *s))
    struct.pack_into("<I", d, 0x20, shoff)
    struct.pack_into("<HHH", d, 0x2E, 40, len(secs), shstr)
    open(args.output, "wb").write(d)


if __name__ == "__main__":
    main()
