#!/usr/bin/env python3
"""Write a function of an ifs-root shared object as an asm body for tools/splicefn.py: instructions as `.short`, pool
words that need a relocation (`@PLT` imports, `@GOT` slots, the original's text relocations of non-PIC code) by
symbol, the rest raw.

parkfn.py <original.so> <start> <end> <rebuilt.elf> [--rename FILE] > body.s

Symbol names come from the rebuilt ELF, whose PLT and GOT must already have the original's order; `--rename` takes
a tools/gotorder.py order file to map renamed GOT symbols back to their source names. `--orig-got` names GOT slots
from the original's own relocations instead, once the rebuilt layout matches it."""
import argparse
import re
import struct
import subprocess


def sections(path):
    out = subprocess.run(["sh4-unknown-linux-gnu-readelf", "-S", "-W", path], capture_output=True, text=True).stdout
    secs = {}
    for line in out.splitlines():
        p = line.replace("[ ", "[").split()
        if len(p) > 6 and p[1].startswith("."):
            secs[p[1]] = (int(p[3], 16), int(p[5], 16))
    return secs


def relocs(path, section):
    out = subprocess.run(["sh4-unknown-linux-gnu-readelf", "-r", "-W", path], capture_output=True, text=True).stdout
    rows = []
    cur = None
    for line in out.splitlines():
        m = re.match(r"Relocation section '([^']+)'", line)
        if m:
            cur = m.group(1)
            continue
        p = line.split()
        if cur == section and len(p) >= 3 and re.fullmatch(r"[0-9a-f]{8}", p[0]):
            rows.append(p)
    return rows


def symbols(path):
    out = subprocess.run(["sh4-unknown-linux-gnu-nm", "-n", path], capture_output=True, text=True).stdout
    by_addr = {}
    for line in out.splitlines():
        p = line.split()
        if len(p) == 3 and p[1] in "TtDdBbRr" and "." not in p[2]:
            by_addr.setdefault(int(p[0], 16), p[2])
    return by_addr


def textrels(d):
    phoff, = struct.unpack_from("<I", d, 0x1C)
    phnum, = struct.unpack_from("<H", d, 0x2C)
    loads, dyn = [], None
    for i in range(phnum):
        t, off, va, _, fs, _, _, _ = struct.unpack_from("<8I", d, phoff + 32 * i)
        if t == 1:
            loads.append((va, off, fs))
        elif t == 2:
            dyn = va

    def at(va):
        for base, off, fs in loads:
            if base <= va < base + fs:
                return off + va - base
        raise ValueError(hex(va))

    tags = {}
    i = at(dyn)
    while True:
        tag, val = struct.unpack_from("<II", d, i)
        if tag == 0:
            break
        tags.setdefault(tag, val)
        i += 8
    rels = {}
    for i in range(at(tags[7]), at(tags[7]) + tags[8], 12):
        off, info, addend = struct.unpack_from("<IIi", d, i)
        sym = info >> 8
        name = None
        if sym:
            n, = struct.unpack_from("<I", d, at(tags[6]) + 16 * sym)
            name = d[at(tags[5]) + n:d.index(b"\0", at(tags[5]) + n)].decode()
        rels[off] = (info & 0xFF, name, addend)
    return rels


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("original")
    ap.add_argument("start", type=lambda s: int(s, 16))
    ap.add_argument("end", type=lambda s: int(s, 16))
    ap.add_argument("elf")
    ap.add_argument("--rename")
    ap.add_argument("--orig-got", action="store_true")
    args = ap.parse_args()
    data = open(args.original, "rb").read()
    code = data[args.start:args.end]
    secs = sections(args.elf)
    got, _ = secs[".got"]
    imports = {int(p[0], 16) - got: p[4].split("@")[0] for p in relocs(args.elf, ".rela.plt")}
    by_addr = symbols(args.elf)
    names = {}
    for p in relocs(args.elf, ".rela.got"):
        off = int(p[0], 16) - got
        if p[2] == "R_SH_RELATIVE":
            names[off] = by_addr[int(p[3], 16)]
        else:
            names[off] = p[4].split("@")[0]
    if args.orig_got:
        for at_, (kind, name, addend) in textrels(data).items():
            off = at_ - got
            if 0 <= off < secs[".got"][1]:
                if kind == 165 and addend in by_addr:
                    names[off] = by_addr[addend]
                elif kind == 163 and name:
                    names[off] = name
    if args.rename:
        plain = {l.strip() for l in open(args.rename) if l.strip() and not l.startswith("=")}
        for off, n in names.items():
            base = n.rsplit("_", 1)[0]
            if base in plain:
                names[off] = base
    got_end = max(names) + 4

    def half(a):
        return struct.unpack_from("<H", code, a - args.start)[0]

    def word(a):
        return struct.unpack_from("<I", code, a - args.start)[0]

    pool = {}
    labels = {}
    halfs = set()
    n = args.start
    insns = []
    while n < args.end:
        insns.append(n)
        n += 2
    for a in insns:
        if a in pool or a - 2 in pool or a in halfs:
            continue
        op = half(a)
        if op >> 12 == 0x9:
            halfs.add(a + 4 + (op & 0xff) * 2)
        elif op >> 12 == 0xd or op >> 8 == 0xc7:
            t = (a & ~3) + 4 + (op & 0xff) * 4
            if not args.start <= t < args.end:
                continue
            pool.setdefault(t, None)
            if op >> 8 == 0xc7:
                continue
            rn = (op >> 8) & 15
            v = word(t)
            b = a + 2
            jump = None
            for _ in range(20):
                if not args.start <= b < args.end:
                    break
                o = half(b)
                if jump is not None:
                    nxt, jump = jump, None
                elif o >> 12 == 0xA:
                    disp = o & 0xFFF
                    disp -= 0x1000 if disp & 0x800 else 0
                    jump = b + 4 + disp * 2
                    nxt = b + 2
                else:
                    nxt = b + 2
                if o == (rn << 8) | 0x03:
                    target = (b + 4 + v) & 0xFFFFFFFF
                    entry = struct.unpack_from("<HH", data, target) if target + 24 <= len(data) else None
                    slot = None
                    if entry == (0xD004, 0x00CE):
                        slot, = struct.unpack_from("<I", data, target + 20)
                    elif entry == (0xD001, 0x00CE):
                        slot, = struct.unpack_from("<I", data, target + 8)
                    if slot in imports:
                            labels[b] = ".Lpark%x" % b
                            pool[t] = "%s@PLT-(%s+2-(.))" % (imports[slot], labels[b])
                    break
                if rn == 0 and (o & 0xF0FF) == 0x00CE:
                    if v < got_end and v % 4 == 0 and v in names:
                        pool[t] = "%s@GOT" % names[v]
                    break
                if (o >> 8) & 15 == rn and o >> 12 in (0x6, 0xd, 0xe, 0x9):
                    break
                b = nxt
    rels = textrels(data)
    for t in pool:
        if pool[t] is None and t in rels:
            kind, name, addend = rels[t]
            if kind == 1 and name:
                pool[t] = name if not addend else "%s+%d" % (name, addend)
            elif kind == 165:
                pool[t] = by_addr[addend]
    a = args.start
    while a < args.end:
        if a in pool:
            print("\t.long\t%s" % (pool[a] or "0x%08x" % word(a)))
            a += 4
            continue
        print("\t.short\t0x%04x" % half(a))
        if a in labels:
            print("%s:" % labels[a])
        a += 2


if __name__ == "__main__":
    main()
