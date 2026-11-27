#!/usr/bin/env python3
"""Place a compiled object at its .text address in the firmware: print its section spans as a linkasm `object` line
and its section addresses as placement lines. Data sections are found through the literal words of the code."""
import argparse
import collections
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(__file__))
from objmatch import sections, symbols, v2o


def dynsyms(d):
    phoff = struct.unpack_from("<I", d, 0x1C)[0]
    tags = {}
    for i in range(struct.unpack_from("<H", d, 0x2C)[0]):
        t, _, va = struct.unpack_from("<3I", d, phoff + 32 * i)
        if t == 2:
            o = v2o(d, va)
            while True:
                tag, val = struct.unpack_from("<II", d, o)
                o += 8
                if tag == 0:
                    break
                tags[tag] = val
    if 6 not in tags:
        return {}
    strtab, symtab = v2o(d, tags[5]), v2o(d, tags[6])
    out = {}
    for i in range(1, struct.unpack_from("<I", d, v2o(d, tags[4]) + 4)[0]):
        nm, value, _, _, _, shndx = struct.unpack_from("<IIIBBH", d, symtab + 16 * i)
        if shndx:
            out[d[strtab + nm:d.index(b"\0", strtab + nm)].decode()] = value
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("binary")
    ap.add_argument("object")
    ap.add_argument("text", type=lambda s: int(s, 16))
    ap.add_argument("--name", default=None)
    args = ap.parse_args()
    d = open(args.binary, "rb").read()
    o = open(args.object, "rb").read()
    secs = sections(o)
    syms = list(symbols(o, secs))
    placed = {}
    cur = args.text
    for i, s in enumerate(secs):
        if s[2] == 1 and s[3] & 4 and s[6]:
            align = max(s[9], 1)
            cur = (cur + align - 1) // align * align
            placed[s[0]] = cur
            cur += s[6]
    bases = collections.defaultdict(collections.Counter)
    extern = collections.defaultdict(collections.Counter)
    for s in secs:
        if s[2] != 4 or secs[s[8]][0] not in placed:
            continue
        at, code_off = placed[secs[s[8]][0]], secs[s[8]][5]
        for i in range(s[6] // 12):
            off, info, addend = struct.unpack_from("<IIi", o, s[5] + 12 * i)
            if info & 0xff != 1:
                continue
            _, name, value, size, sinfo, shndx = syms[info >> 8]
            word = struct.unpack_from("<I", d, v2o(d, at + off))[0]
            addend += struct.unpack_from("<i", o, code_off + off)[0]
            if shndx == 0:
                extern[name][word - addend] += 1
                continue
            if shndx >= len(secs) or secs[shndx][0] in placed:
                continue
            bases[secs[shndx][0]][word - value - addend] += 1
    for sec, c in bases.items():
        (base, n), = c.most_common(1)
        if sum(c.values()) != n:
            sys.exit("%s: %s placements disagree: %s" % (args.object, sec, dict(c)))
        placed[sec] = base
    unplaced = {i for i, s in enumerate(secs) if s[2] in (1, 8) and s[3] & 2 and s[6] and s[0] not in placed}
    if unplaced:
        dyn = dynsyms(d)
        for _, name, value, size, info, shndx in syms:
            if shndx in unplaced and info >> 4 and name in dyn:
                placed.setdefault(secs[shndx][0], dyn[name] - value)
    for i, s in enumerate(secs):
        if s[2] != 1 or not s[3] & 2 or not s[6] or s[0] in placed:
            continue
        rels = [r for r in secs if r[2] == 4 and r[8] == i]
        blob = bytearray(o[s[5]:s[5] + s[6]])
        for r in rels:
            for j in range(r[6] // 12):
                off, info, addend = struct.unpack_from("<IIi", o, r[5] + 12 * j)
                _, name, value, size, sinfo, shndx = syms[info >> 8]
                if info & 0xff != 1 or not 0 < shndx < len(secs) or secs[shndx][0] not in placed:
                    break
                addend += struct.unpack_from("<i", blob, off)[0]
                struct.pack_into("<I", blob, off, placed[secs[shndx][0]] + value + addend & 0xffffffff)
            else:
                continue
            break
        else:
            if not rels:
                continue
            ph = struct.unpack_from("<I", d, 0x1C)[0]
            hits = []
            for k in range(struct.unpack_from("<H", d, 0x2C)[0]):
                t, off, va, _, fs, _, _, _ = struct.unpack_from("<8I", d, ph + 32 * k)
                at = d.find(blob, off, off + fs) if t == 1 else -1
                while at >= 0:
                    if (at - off) % max(s[9], 1) == 0:
                        hits.append(va + at - off)
                    at = d.find(blob, at + 1, off + fs)
            if len(hits) == 1:
                placed[s[0]] = hits[0]
    spans = {}
    for name, addr in placed.items():
        size = next(s[6] for s in secs if s[0] == name)
        out = "." + name.split(".")[1]
        a, b = spans.get(out, (addr, addr + size))
        spans[out] = (min(a, addr), max(b, addr + size))
    for name, addr in sorted(placed.items(), key=lambda x: x[1]):
        print("place %s %s %08x" % (os.path.basename(args.object), name, addr))
    unplaced = [s[0] for s in secs if s[2] in (1, 8) and s[3] & 2 and s[6] and s[0] not in placed]
    if unplaced:
        sys.exit("%s: no address for %s" % (args.object, " ".join(unplaced)))
    for name, c in sorted(extern.items()):
        (addr, n), = c.most_common(1)
        if sum(c.values()) != n:
            sys.exit("%s: references to %s disagree: %s" % (args.object, name, dict(c)))
        print("extern %s %08x" % (name, addr))
    print("object %s %s" % (args.name or os.path.basename(args.object),
                            " ".join("%s %08x %08x" % (k, a, b) for k, (a, b) in sorted(spans.items()))))


if __name__ == "__main__":
    main()
