#!/usr/bin/env python3
"""Assembly units for the parts of a firmware executable not built from source, linked in place by ld."""
import argparse
import bisect
import os
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(__file__))
from objmatch import sections, symbols


def segments(d):
    ph = struct.unpack_from("<I", d, 0x1C)[0]
    out = []
    for i in range(struct.unpack_from("<H", d, 0x2C)[0]):
        t, off, va, _, fs, ms, fl, _ = struct.unpack_from("<8I", d, ph + 32 * i)
        if t == 1:
            out.append((off, va, fs))
    return out


class Image:
    def __init__(self, path, gendir=None):
        self.d = open(path, "rb").read()
        if self.d[:4] == b"\x7fELF":
            self.segs = segments(self.d)
        else:
            self.segs = [(int(p[2], 16), int(p[3], 16), int(p[4], 16))
                         for p in (l.split() for l in open(os.path.join(gendir, "layout.txt")))
                         if p[0] == "part" and int(p[3], 16)]

    def get(self, a, n):
        for off, va, fs in self.segs:
            if va <= a and a + n <= va + fs:
                return self.d[off + a - va:off + a - va + n]
        return bytes(n)

    def word(self, a):
        return struct.unpack("<I", self.get(a, 4))[0]


def load_regions(gendir):
    regions = []
    for line in open(os.path.join(gendir, "layout.txt")):
        p = line.split()
        if p[0] == "region" and p[1] != "tail":
            regions.append((int(p[2], 16), int(p[3], 16), p[4]))
    regions.sort()
    return regions


interior = {}
gcnames = {}
namepos = {}
textalign = [5]


def load_config(path):
    secs, units, syms, imports, gcrefs = [], [], {}, {}, {}
    weak, order, aligns = set(), [], []
    interior.clear()
    gcnames.clear()
    namepos.clear()
    textalign[0] = 5
    for line in open(path):
        p = line.split("#", 1)[0].split()
        if not p:
            continue
        if p[0] == "section":
            secs.append((p[1], int(p[2], 16), int(p[3], 16)))
        elif p[0] == "object":
            units.append((p[1], {s: (int(a, 16), int(b, 16)) for s, a, b in zip(p[2::3], p[3::3], p[4::3])}))
        elif p[0] == "export":
            syms[int(p[2], 16)] = (p[1], p[3], int(p[4]))
            if "late" not in p[5:]:
                order.append(p[1])
            if "weak" in p[5:]:
                weak.add(p[1])
        elif p[0] == "import":
            imports[int(p[2], 16) or -1 - len(imports)] = p[1]
            for t in p[3:]:
                if t.startswith("size="):
                    for k in range(1, int(t[5:])):
                        interior[int(p[2], 16) + k] = "%s+%d" % (p[1], k)
            order.append(p[1])
            if "weak" in p[3:]:
                weak.add(p[1])
        elif p[0] == "align":
            aligns.append((p[1], int(p[2])))
        elif p[0] == "hashorder":
            weak.add(None)
            if "split" in p[1:]:
                weak.add("")
        elif p[0] == "textalign":
            textalign[0] = int(p[1])
        elif p[0] == "gcref":
            gcrefs.setdefault(int(p[1]), []).extend(p[2:])
        elif p[0] == "namepos":
            namepos[p[1]] = int(p[2], 16) + (int(p[3]) / 1000 if len(p) > 3 else 0)
        elif p[0] == "gcname":
            gcnames[p[1]] = int(p[2], 16) + (int(p[3]) / 1000 if len(p) > 3 else 0)
    return secs, units, syms, imports, gcrefs, weak, order, aligns


def object_symbols(path, placed):
    o = open(path, "rb").read()
    secs = sections(o)
    out = {}
    for _, name, value, size, info, shndx in symbols(o, secs):
        if info >> 4 != 1 or shndx == 0 or shndx >= len(secs):
            continue
        sec = secs[shndx][0]
        if sec in placed:
            out[placed[sec] + value] = name
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("binary")
    ap.add_argument("gendir", help="asmtree gen directory (layout.txt with region kinds)")
    ap.add_argument("config", help="sections, real objects, exports and imports")
    ap.add_argument("outdir")
    ap.add_argument("--objects", help="directory of the real objects")
    ap.add_argument("--placement", help="'object section address' lines: where the real objects' sections are")
    ap.add_argument("--need-file", help="FUN_/d_/s_xxxxxxxx names the real objects reference, one per line")
    ap.add_argument("--align-units", action="store_true",
                    help="give `align` alignments to the unit sections that start on such a boundary")
    ap.add_argument("--object-refs", action="store_true",
                    help="in hashorder split, a word pointing inside an exported object counts as a reference to it")
    ap.add_argument("--pic", metavar="ORIGINAL", help="the original ELF: name the GOT and PLT words of PIC code")
    args = ap.parse_args()

    img = Image(args.binary, args.gendir)
    regions = load_regions(args.gendir)
    starts = [r[0] for r in regions]
    secs, objects, exports, imports, gcrefs, weak, order, aligns = load_config(args.config)

    known = {}
    if args.placement:
        placed = {}
        for line in open(args.placement):
            obj, sec, addr = line.split()
            placed.setdefault(obj, {})[sec] = int(addr, 16)
        for obj, secmap in placed.items():
            known.update(object_symbols(os.path.join(args.objects, obj), secmap))

    # units: the gaps between real objects, per output section, in link order
    nunits = len(objects) + 1
    gaps = {i: {} for i in range(nunits)}
    for name, lo, hi in secs:
        cur = lo
        for i, (_, spans) in enumerate(objects):
            if name in spans:
                a, b = spans[name]
                if a > cur:
                    gaps[i][name] = (cur, a)
                cur = max(cur, b)
        if hi > cur:
            gaps[len(objects)][name] = (cur, hi)
    owner = []
    for u, g in gaps.items():
        for name, (a, b) in g.items():
            owner.append((a, b, u))
    owner.sort()
    ostarts = [o[0] for o in owner]

    def unit_of(a):
        k = bisect.bisect_right(ostarts, a) - 1
        if k >= 0 and owner[k][0] <= a < owner[k][1]:
            return owner[k][2]
        return None

    known = {v: n for v, n in known.items() if unit_of(v) is None}
    need = {}
    for line in (open(args.need_file).read().splitlines() if args.need_file else []):
        p = line.split()
        if not p:
            continue
        n = p[0]
        v = int(p[1], 16) if len(p) > 1 else int(n.split("_", 1)[1], 16)
        if v in imports or v in exports and exports[v][0] == n:
            continue
        if unit_of(v) is None:
            sys.exit("%s is not in a unit" % n)
        need.setdefault(v, []).append(n)

    # pass 1: symbolic words and the labels they need
    refs = {}
    labels = {u: set() for u in range(nunits)}
    globl = set()
    for u, g in gaps.items():
        for name, (a, b) in g.items():
            k = max(0, bisect.bisect_right(starts, a) - 1)
            while k < len(regions) and regions[k][0] < b:
                ra, rb, kind = regions[k]
                k += 1
                if kind != "data":
                    continue
                for w in range(max(ra, a) + (-max(ra, a)) % 4, min(rb, b) - 3, 4):
                    v = img.word(w)
                    if v in imports:
                        refs[w] = imports[v]
                    elif v in exports:
                        refs[w] = exports[v][0]
                    elif v in known:
                        refs[w] = known[v]
                    elif v in interior:
                        refs[w] = interior[v]
                    else:
                        t = unit_of(v)
                        if t is None:
                            continue
                        lab = "A_%08x" % v
                        refs[w] = lab
                        labels[t].add(v)
                        if t != u:
                            globl.add(v)

    after = {}
    if args.pic:
        from linkso import Dyn, scan_pool
        dyn = Dyn(open(args.pic, "rb").read())
        gotslots = {off - dyn.got: n for off, t, n, _ in dyn.relas(7, 8) if t == 163}
        pltrel = [n for off, t, n, _ in dyn.relas(23, 2)]
        o = dyn.d
        osecs = sections(o)
        pltbase = next((s[4] for s in osecs if s[0] == ".plt"), None)
        if pltbase is not None:
            plt = {pltbase + 28 * (i + 1): n for i, n in enumerate(pltrel)}
        else:
            init = dyn.tags[12]
            slots = {off: n for off, t, n, _ in dyn.relas(23, 2)}
            plt = {}
            for a in range(init & ~3, init + 28 * (len(slots) + 8) + 0x200, 4):
                n = slots.get(struct.unpack_from("<I", o, dyn.at(a))[0])
                if n is not None and n not in plt.values():
                    plt[a - 20] = n
        for u, g in gaps.items():
            if ".text" in g:
                a, b = g[".text"]
                pool, aft = scan_pool(img, a, b, plt, gotslots)
                for t, e in pool.items():
                    refs[t] = e
                after.update(aft)

    first = {}
    if "" in weak:
        for v, (n, _, _) in exports.items():
            if unit_of(v) is not None:
                first[n] = unit_of(v)
        pos = {}
        for v, (n, _, _) in exports.items():
            pos[n] = v
        objs = sorted((v, v + size, n) for v, (n, typ, size) in exports.items() if typ == "object" and size)
        ostart = [o[0] for o in objs]
        for w, n in refs.items():
            n = n.split("+")[0].split("@")[0]
            if n.startswith("A_") and args.object_refs:
                t = int(n[2:], 16)
                k = bisect.bisect_right(ostart, t) - 1
                if k >= 0 and objs[k][0] < t < objs[k][1]:
                    n = objs[k][2]
            u = unit_of(w)
            if u is not None and first.get(n, nunits) > u:
                first[n] = u
            if u is not None and first[n] == u:
                pos[n] = min(pos.get(n, w), w) if unit_of(pos.get(n, w)) == u else w
        for n, a in namepos.items():
            first[n] = unit_of(int(a) & ~1)
            pos[n] = a
        for n, a in gcnames.items():
            u = unit_of(int(a) & ~1)
            if u is None:
                u = next(i for i, (_, spans) in enumerate(objects)
                         if spans.get(".text", (0, 0))[0] <= int(a) < spans.get(".text", (0, 0))[1])
            if first.get(n, nunits) > u or (first[n] == u and a < pos.get(n, a + 1)):
                first[n] = u
                pos[n] = a
            gcrefs.setdefault(u, []).append(n)
        order = sorted(order, key=lambda n: pos.get(n, 0))

    os.makedirs(args.outdir, exist_ok=True)
    for u, g in gaps.items():
        out = open(os.path.join(args.outdir, "unit%d.s" % u), "w")
        out.write("! generated by linkasm.py from %s, do not edit\n" % os.path.basename(args.binary))
        if "" in weak:
            mine = [n for n in order if first.get(n) == u]
            here = {exports[v][0] for v in exports if unit_of(v) == u} | set(imports.values())
            out.write("".join("\t.%s %s\n" % ("weak" if n in weak and n in here else "global", n) for n in mine))
            out.write("".join("\t.set .Lweak_%s, %s\n" % (n, n) for n in mine if n in weak and n in imports.values()))
            out.write("".join("\t.weak %s\n" % n for n in imports.values() if n in weak and n not in mine))
        elif u == 0 and None in weak:
            here = {exports[v][0] for v in exports if unit_of(v) == 0} | set(imports.values())
            out.write("".join("\t.%s %s\n" % ("weak" if n in weak and n in here else "global", n) for n in order))
            out.write("".join("\t.set .Lweak_%s, %s\n" % (n, n) for n in order if n in weak and n in imports.values()))
        elif None in weak:
            out.write("".join("\t.weak %s\n" % n for n in imports.values() if n in weak))
        for name, (a, b) in g.items():
            flags = {".text": '"ax",@progbits', ".init": '"ax",@progbits', ".fini": '"ax",@progbits', ".bss": '"aw",@nobits'}.get(name, '"a",@progbits' if name == ".rodata" else '"aw",@progbits')
            align = next(k for k in (range(textalign[0], -1, -1) if name in (".text", ".fini") else (2, 1, 0))
                         if a % (1 << k) == 0)
            if args.align_units and a % (1 << dict(aligns).get(name, 0)) == 0:
                align = max(align, dict(aligns).get(name, 0))
            out.write('\n\t.section %s,%s\n\t.p2align %d\n' % (name, flags, align))
            root = "__unit%d_%s" % (u, name[1:])
            out.write("\t.global %s\n%s%s:\n" % (root, "\t.hidden %s\n" % root if None in weak else "", root))
            here = (set(v for v in labels[u] if a <= v < b) | set(v for v in exports if a <= v < b and unit_of(v) == u)
                    | set(v for v in need if a <= v < b))
            for v in sorted(here & globl):
                out.write("\t.global A_%08x\n" % v)
                if None in weak:
                    out.write("\t.hidden A_%08x\n" % v)
            for v in sorted(x for x in here if x in need):
                for n in need[v]:
                    out.write("\t.global %s\n" % n)
                    if None in weak and n not in order:
                        out.write("\t.hidden %s\n" % n)
            for v in sorted(x for x in here if x in exports):
                n, typ, size = exports[v]
                out.write("\t.%s %s\n\t.type %s,@%s\n\t.size %s,%d\n" % ("weak" if n in weak else "global", n, n, typ, n, size))
            marks = sorted(here)
            if name == ".bss":
                cur = a
                for v in marks + [b]:
                    if v > cur:
                        out.write("\t.zero %d\n" % (v - cur))
                        cur = v
                    if v < b:
                        emit_label(out, v, exports, need)
                continue
            emit_bytes(out, img, a, b, marks, refs, exports, need, after)
        if u in gcrefs:
            out.write('\n\t.section .text.gcref,"ax",@progbits\n')
            out.write("".join("\t.ualong %s\n" % n for n in gcrefs[u]))
        out.close()
    if aligns:
        with open(os.path.join(args.outdir, "align.s"), "w") as out:
            for name, power in aligns:
                out.write('\t.section %s,"%s",@%s\n\t.p2align %d\n' % (
                    name, {".rodata": "a", ".text": "ax"}.get(name, "aw"), "nobits" if name == ".bss" else "progbits",
                    power))
    print("%d units, %d symbolic words, %d cross-unit labels" % (nunits, len(refs), len(globl)))


def emit_label(out, v, exports, need):
    if v in exports:
        out.write("%s:\n" % exports[v][0])
    if v in need:
        out.write("".join("%s:\n" % n for n in need[v]))
    out.write("A_%08x:\n" % v)


def emit_bytes(out, img, a, b, marks, refs, exports, need, after={}):
    mi = 0
    cur = a
    data = img.get(a, b - a)
    while cur < b:
        while mi < len(marks) and marks[mi] <= cur:
            if marks[mi] == cur:
                emit_label(out, cur, exports, need)
            mi += 1
        if cur in after:
            out.write("%s:\n" % after[cur])
        nxt = marks[mi] if mi < len(marks) else b
        if cur in refs and cur + 4 <= nxt:
            out.write("\t.ualong %s\n" % refs[cur])
            cur += 4
            continue
        end = min(nxt, b)
        r = next((x for x in range(cur + 1, end) if x in refs or x in after), end)
        chunk = data[cur - a:r - a]
        for i in range(0, len(chunk), 16):
            out.write("\t.byte %s\n" % ",".join("0x%02x" % c for c in chunk[i:i + 16]))
        cur = r


if __name__ == "__main__":
    main()
