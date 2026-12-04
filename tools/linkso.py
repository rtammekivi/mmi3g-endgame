#!/usr/bin/env python3
"""Assembly units for the parts of a PIC shared object not built from source, linked in place by ld -shared.

Code stays raw halfwords except the pool words ld has to see: `@PLT` calls and `@GOT` loads, so it builds the PLT
and GOT again. GOTOFF, GOTPC and bsrf offsets keep their values because everything links at its original address.
Data words with an R_SH_RELATIVE relocation become labels, imports' GLOB_DAT slots keep their names, and GOT slots
of hidden symbols get names in ascending ld hash buckets, so the slots come out in the original order."""
import argparse
import bisect
import io
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(__file__))
from gotorder import bucket
from linkasm import Image, emit_bytes, emit_label
from objmatch import sections, symbols


class Dyn:
    def __init__(self, d):
        self.d = d
        phoff, = struct.unpack_from("<I", d, 0x1C)
        phnum, = struct.unpack_from("<H", d, 0x2C)
        self.loads, dyn = [], None
        for i in range(phnum):
            t, off, va, _, fs, _, _, _ = struct.unpack_from("<8I", d, phoff + 32 * i)
            if t == 1:
                self.loads.append((va, off, fs))
            elif t == 2:
                dyn = va
        self.tags = {}
        i = self.at(dyn)
        while True:
            tag, val = struct.unpack_from("<II", d, i)
            if tag == 0:
                break
            self.tags.setdefault(tag, val)
            i += 8
        self.got = self.tags[3]

    def at(self, va):
        for base, off, fs in self.loads:
            if base <= va < base + fs:
                return off + va - base
        raise ValueError(hex(va))

    def symname(self, index):
        n, = struct.unpack_from("<I", self.d, self.at(self.tags[6]) + 16 * index)
        s = self.at(self.tags[5]) + n
        return self.d[s:self.d.index(b"\0", s)].decode()

    def strorder(self, late=False):
        nsyms, = struct.unpack_from("<I", self.d, self.at(self.tags[4]) + 4)
        names = []
        for i in range(1, nsyms):
            n, _, _, info, _, shndx = struct.unpack_from("<IIIBBH", self.d, self.at(self.tags[6]) + 16 * i)
            first = self.tags.get(1, n + 1)
            if n and shndx != 0xFFF1 and (n > first if late else n < first):
                names.append((n, self.symname(i)))
        return [name for _, name in sorted(names)]

    def merged(self):
        nsyms, = struct.unpack_from("<I", self.d, self.at(self.tags[4]) + 4)
        out = set()
        for i in range(1, nsyms):
            n, = struct.unpack_from("<I", self.d, self.at(self.tags[6]) + 16 * i)
            if n and self.d[self.at(self.tags[5]) + n - 1] != 0:
                out.add(self.symname(i))
        return out

    def imports(self):
        nsyms, = struct.unpack_from("<I", self.d, self.at(self.tags[4]) + 4)
        out = set()
        for i in range(1, nsyms):
            n, _, _, info, _, shndx = struct.unpack_from("<IIIBBH", self.d, self.at(self.tags[6]) + 16 * i)
            if n and shndx == 0:
                out.add(self.symname(i))
        return out

    def hashname(self, name):
        if not hasattr(self, "_hashnames"):
            self._hashnames = {}
            if 0x6FFFFFF0 in self.tags and 0x6FFFFFFE in self.tags:
                vers, off = {}, self.at(self.tags[0x6FFFFFFE])
                while True:
                    _, cnt, _, aux, nxt = struct.unpack_from("<HHIII", self.d, off)
                    a = off + aux
                    for _ in range(cnt):
                        _, _, other, vname, anxt = struct.unpack_from("<IHHII", self.d, a)
                        s = self.at(self.tags[5]) + vname
                        vers[other] = self.d[s:self.d.index(b"\0", s)].decode()
                        a += anxt
                    if not nxt:
                        break
                    off += nxt
                nsyms, = struct.unpack_from("<I", self.d, self.at(self.tags[4]) + 4)
                for i in range(1, nsyms):
                    shndx, = struct.unpack_from("<H", self.d, self.at(self.tags[6]) + 16 * i + 14)
                    v, = struct.unpack_from("<H", self.d, self.at(self.tags[0x6FFFFFF0]) + 2 * i)
                    if shndx == 0 and (v & 0x7FFF) in vers:
                        n = self.symname(i)
                        self._hashnames[n] = "%s@@%s" % (n, vers[v & 0x7FFF])
        return self._hashnames.get(name, name)

    def relas(self, tag, size):
        out = []
        if tag not in self.tags:
            return out
        for i in range(self.at(self.tags[tag]), self.at(self.tags[tag]) + self.tags[size], 12):
            off, info, addend = struct.unpack_from("<IIi", self.d, i)
            out.append((off, info & 0xFF, self.symname(info >> 8) if info >> 8 else None, addend))
        return out


def load_config(path):
    secs, objects, exports, gotnames, provided, options = [], [], {}, {}, set(), set()
    for line in open(path):
        p = line.split("#", 1)[0].split()
        if not p:
            continue
        if p[0] == "section":
            secs.append((p[1], int(p[2], 16), int(p[3], 16)))
        elif p[0] == "object":
            objects.append((p[1], {s: (int(a, 16), int(b, 16)) for s, a, b in zip(p[2::3], p[3::3], p[4::3])}))
        elif p[0] == "export":
            exports[int(p[2], 16)] = (p[1], p[3], int(p[4]))
        elif p[0] == "got":
            gotnames[int(p[1], 16)] = p[2]
        elif p[0] == "provide":
            provided.update(p[1:])
        elif p[0] == "gotwalk":
            options.add("gotwalk-" + p[1])
        elif p[0] == "textalign":
            options.add("textalign-" + p[1])
        elif p[0] == "gotword":
            options.add("gotword:%x:%s" % (int(p[1], 16), p[2]))
        elif p[0] == "dataname":
            options.add(("dataname", p[1]))
        elif p[0] == "datakeep":
            options.add(("datakeep", int(p[1], 16), int(p[2], 16)))
        elif p[0] == "strafter":
            options.add(("strafter", p[1], p[2]))
    return secs, objects, exports, gotnames, provided, options


def read_object(path, spans):
    o = open(path, "rb").read()
    secs = sections(o)
    place = {}
    for i, s in enumerate(secs):
        if s[0] in spans and s[3] & 2:
            a, b = spans[s[0]]
            if s[6] > b - a:
                sys.exit("%s: %s is %d bytes, its span %x-%x has %d" % (path, s[0], s[6], a, b, b - a))
            place[i] = a
    cursor = {n: a + max([secs[i][6] for i in place if secs[i][0] == n] + [0]) for n, (a, b) in spans.items()}
    for i, s in enumerate(secs):
        base = "." + s[0].split(".")[1] if s[0].count(".") > 1 else None
        if base in spans and s[3] & 2 and s[6] and i not in place:
            al = max(s[9], 1)
            place[i] = (cursor[base] + al - 1) // al * al
            cursor[base] = place[i] + s[6]
    for i, s in enumerate(secs):
        if s[3] & 2 and s[6] and i not in place and s[0] in (".text", ".rodata", ".data", ".bss"):
            sys.exit("%s: %s has no span in the object line" % (path, s[0]))
    syms = list(symbols(o, secs))
    names = {idx: n for idx, n, _, _, _, _ in syms}
    defined, undef = {}, {}
    for idx, n, val, size, info, shndx in syms:
        if not n:
            continue
        if shndx == 0:
            undef[idx] = n
        elif info >> 4 == 1 and shndx in place:
            defined.setdefault(place[shndx] + val, n)
    relocs = []
    for s in secs:
        if s[2] == 4 and s[8] in place:
            for k in range(s[6] // 12):
                off, info, addend = struct.unpack_from("<IIi", o, s[5] + 12 * k)
                if secs[s[8]][2] != 8:
                    addend += struct.unpack_from("<i", o, secs[s[8]][5] + off)[0]
                relocs.append((place[s[8]] + off, info & 0xFF, names.get(info >> 8), info >> 8 in undef, addend))
    return defined, relocs


def scan_pool(img, lo, hi, plt, gotslots):
    def half(a):
        return struct.unpack("<H", img.get(a, 2))[0]

    pool, after = {}, {}
    halfs = set()
    for a in range(lo, hi, 2):
        if a in pool or a - 2 in pool or a in halfs:
            continue
        op = half(a)
        if op >> 12 == 0x9:
            halfs.add(a + 4 + (op & 0xFF) * 2)
            continue
        if op >> 12 != 0xD and op >> 8 != 0xC7:
            continue
        t = (a & ~3) + 4 + (op & 0xFF) * 4
        if not lo <= t < hi:
            continue
        pool.setdefault(t, None)
        if op >> 8 == 0xC7:
            continue
        rn = (op >> 8) & 15
        v = img.word(t)
        b, jump, r = a + 2, None, rn
        local = False
        branches = []
        for _ in range(400):
            if not lo <= b < hi:
                break
            o = half(b)
            if o >> 8 in (0x89, 0x8B, 0x8D, 0x8F):
                branches.append((b + 4 + ((o & 0xFF) ^ 0x80) * 2 - 0x100, r))
            if jump is not None:
                nxt, jump = jump, None
            elif o >> 12 == 0xA:
                disp = o & 0xFFF
                disp -= 0x1000 if disp & 0x800 else 0
                jump = b + 4 + disp * 2
                nxt = b + 2
            else:
                nxt = b + 2
            if o == 0x6003 | (r << 4) and v in gotslots:
                r = 0
                b = nxt
                continue
            if o == (r << 8) | 0x03:
                target = (b + 4 + v) & 0xFFFFFFFF
                if target in plt:
                    after[b + 2] = ".Lplt%x" % (b + 2)
                    pool[t] = "%s@PLT-(%s+2-(.))" % (plt[target], after[b + 2])
                local = True
                break
            if o == 0x30CC | (r << 8) and v in gotslots:
                pool[t] = "%s@GOT" % gotslots[v]
                break
            if o == 0x300C | (r << 8):
                if (t + v) & 0xFFFFFFFF in plt:
                    pool[t] = "%s@PLT" % plt[(t + v) & 0xFFFFFFFF]
                break
            if r == 0 and (o & 0xF0FF) == 0x00CE:
                if v in gotslots:
                    pool[t] = "%s@GOT" % gotslots[v]
                break
            if (o >> 8) & 15 == r and o >> 12 in (0x6, 0xD, 0xE, 0x9):
                break
            b = nxt
        if pool[t] is None and not local and v in gotslots:
            for b, r in branches:
                for b in range(b, min(hi, b + 16), 2):
                    o = half(b)
                    if r == 0 and (o & 0xF0FF) == 0x00CE:
                        pool[t] = "%s@GOT" % gotslots[v]
                        break
                    if (o >> 8) & 15 == r and o >> 12 in (0x6, 0xD, 0xE, 0x9) or o >> 12 in (0x8, 0xA, 0xB) \
                            or o & 0xF0FF in (0x000B, 0x402B, 0x0003, 0x0023, 0x400B):
                        break
                if pool[t] is not None:
                    break
        if pool[t] is None and not local:
            for b in range(max(lo, a - 1024), min(hi, a + 1024), 2):
                if half(b) == (rn << 8) | 0x03 and (b + 4 + v) & 0xFFFFFFFF in plt and b not in pool \
                        and b - 2 not in pool:
                    after[b + 2] = ".Lplt%x" % (b + 2)
                    pool[t] = "%s@PLT-(%s+2-(.))" % (plt[(b + 4 + v) & 0xFFFFFFFF], after[b + 2])
                    break
    return {t: e for t, e in pool.items() if e}, after


def emit_code(out, img, a, b, marks, pool, after, exports, need, refs={}):
    marks = set(marks)
    while a < b:
        if a in marks:
            emit_label(out, a, exports, need)
        if a in pool or a in refs:
            out.write("\t.long %s\n" % pool.get(a, refs.get(a)))
            a += 4
            continue
        out.write("\t.short 0x%04x\n" % struct.unpack("<H", img.get(a, 2))[0])
        a += 2
        if a in after:
            out.write("%s:\n" % after[a])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("binary")
    ap.add_argument("config")
    ap.add_argument("outdir")
    ap.add_argument("--objects", help="directory with <name>.o for the link description's objects")
    ap.add_argument("--park", action="append", default=[], metavar="NAME:START:END",
                    help="write <outdir>/park/NAME.s, the body at START-END for tools/splicefn.py")
    ap.add_argument("--from-image", action="store_true",
                    help="resolve the objects' other names from the firmware bytes under them and print them")
    args = ap.parse_args()

    img = Image(args.binary)
    dyn = Dyn(img.d)
    secs, objects, exports, gotnames, provided, options = load_config(args.config)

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
    owner = sorted((a, b, u) for u, g in gaps.items() for a, b in g.values())
    ostarts = [o[0] for o in owner]

    def unit_of(a):
        k = bisect.bisect_right(ostarts, a) - 1
        if k >= 0 and owner[k][0] <= a < owner[k][1]:
            return owner[k][2]
        return None

    plt_slots = {off - dyn.got: name for off, kind, name, _ in dyn.relas(0x17, 2)}
    plt = {}
    for va, off, fs in dyn.loads:
        for e in range(va, va + fs - 24, 4):
            h = struct.unpack_from("<HH", img.d, off + e - va)
            if h in ((0xD001, 0x00CE), (0xD004, 0x00CE)):
                slot, = struct.unpack_from("<I", img.d, off + e - va + (8 if h[0] == 0xD001 else 20))
                if slot in plt_slots:
                    plt[e] = plt_slots[slot]
    relas = dyn.relas(7, 8)
    relative = {off: addend for off, kind, name, addend in relas
                if not dyn.got <= off < dyn.got + 0x10000 and kind == 165}
    gottarget = {off - dyn.got: addend for off, kind, name, addend in relas
                 if dyn.got <= off < dyn.got + 0x10000 and kind == 165}

    defined, objrelocs = {}, []
    for name, spans in objects:
        path = os.path.join(args.objects or "", name + ".o")
        if args.objects and os.path.exists(path):
            d, r = read_object(path, spans)
            defined.update(d)
            objrelocs += r
    defnames = set(defined.values())
    exportnames = set(n for n, _, _ in exports.values())
    imports = dyn.imports()
    need, resolved, votes, inobject = {}, {}, {}, {}
    for p, kind, name, undef, addend in objrelocs:
        if (not undef or name in imports or name in defnames or name in exportnames or name in provided
                or name == "_GLOBAL_OFFSET_TABLE_"):
            continue
        m = re.fullmatch(r"(FUN|d|s)_([0-9a-f]{8})", name)
        if m:
            s = int(m.group(2), 16)
            if unit_of(s) is None:
                hits = [(o, sec, s - a) for o, spans in objects for sec, (a, b) in spans.items() if a <= s < b]
                if not hits:
                    sys.exit("%s is not in a unit" % name)
                inobject[name] = hits[0]
                continue
            resolved[name] = s
            continue
        if not args.from_image:
            sys.exit("%s: a name of its own for code still in asm; declare it __asm__(\"FUN_<address>\")" % name)
        w = img.word(p)
        if kind in (2, 161):
            s = w + p - addend
        elif kind == 160:
            s = gottarget.get(w)
        elif kind == 164:
            s = w + dyn.got - addend
        elif kind == 1:
            s = relative.get(p, addend) - addend
        else:
            continue
        if s is not None and unit_of(s & 0xFFFFFFFF) is not None:
            votes.setdefault(name, []).append(s & 0xFFFFFFFF)
    if args.from_image:
        for name, vs in sorted(votes.items()):
            print("%s %08x" % (name, max(set(vs), key=vs.count)))
        return
    for name, s in resolved.items():
        need.setdefault(s, []).append(name)
    cname = dict(defined)
    for s, names in need.items():
        cname.setdefault(s, names[0])

    gotslots, renames, dir32 = {}, {}, {}
    last, last_global = -1, -1
    imported = sorted((off, bucket(dyn.hashname(name))) for off, kind, name, _ in relas if kind == 163)
    for off, kind, name, addend in relas:
        if "gotwalk-single" in options and kind != 163:
            last = max([last] + [b for o, b in imported if o < off])
        if not dyn.got <= off < dyn.got + 0x10000:
            if kind == 1 and name:
                dir32[off] = name + ("%+d" % addend if addend else "")
            elif kind != 165:
                sys.exit("%x: relocation type %d in data" % (off, kind))
            continue
        if kind == 163:
            hb = bucket(dyn.hashname(name))
            if "gotwalk-dynsym" not in options and hb <= last_global:
                sys.exit("%s: bucket %d not above %d" % (name, hb, last_global))
            last_global = hb
            gotslots[off - dyn.got] = name
            continue
        if gotnames.get(addend, "").startswith("="):
            name = gotnames[addend][1:]
            if bucket(name) <= last:
                sys.exit("%s: bucket %d not above %d" % (name, bucket(name), last))
            last = bucket(name)
            gotslots[off - dyn.got] = name
            continue
        if addend in exports and addend not in cname:
            name = exports[addend][0]
            if bucket(name) <= last:
                sys.exit("%s: bucket %d not above %d" % (name, bucket(name), last))
            last = bucket(name)
            gotslots[off - dyn.got] = name
            continue
        if unit_of(addend) is None and addend not in defined:
            sys.exit("%x: an object's GOT symbol at a non-global address needs a 'got <address> =<name>' line" % addend)
        base = cname.get(addend) or gotnames.get(addend, "got_%08x" % addend)
        b, n = min((bucket("%s_%d" % (base, k)), "%s_%d" % (base, k)) for k in range(4000)
                   if bucket("%s_%d" % (base, k)) > last)
        last = b
        gotslots[off - dyn.got] = n
        if addend in cname:
            renames[cname[addend]] = n
            if addend in defined:
                defined[addend] = n
            if addend in need:
                need[addend] = [renames.get(x, x) for x in need[addend]]
        else:
            need.setdefault(addend, []).append(n)

    refs, labels, globl = {}, {u: set() for u in range(nunits)}, set()
    objlabels = set()
    addsyms = {}
    for w, n in dir32.items():
        if unit_of(w) is not None:
            refs[w] = n
    for w, v in relative.items():
        u, t = unit_of(w), unit_of(v)
        if u is None:
            continue
        if t is None:
            if v not in defined:
                hits = [(name, sec, v - a) for name, spans in objects for sec, (a, b) in spans.items() if a <= v < b]
                if not hits:
                    sys.exit("%x: pointer to %x, which is in no unit and no object" % (w, v))
                name, sec, off = hits[0]
                defined[v] = "A_%08x" % v
                addsyms.setdefault(name, []).append("--add-symbol=A_%08x=%s:%#x,global" % (v, sec, off))
                objlabels.add(v)
            refs[w] = defined[v]
            continue
        refs[w] = "A_%08x" % v
        labels[t].add(v)
        if t != u:
            globl.add(v)

    for name, (o, sec, off) in inobject.items():
        addsyms.setdefault(o, []).append("--add-symbol=%s=%s:%#x,global" % (name, sec, off))
    os.makedirs(args.outdir, exist_ok=True)
    with open(os.path.join(args.outdir, "redefine.txt"), "w") as f:
        f.write("".join("--redefine-sym=%s=%s\n" % kv for kv in sorted(renames.items())))
    for name, spans in objects:
        with open(os.path.join(args.outdir, "addsym-%s.txt" % name), "w") as f:
            f.write("".join(a + "\n" for a in sorted(set(addsyms.get(name, [])))))
    if args.park:
        os.makedirs(os.path.join(args.outdir, "park"), exist_ok=True)
        back = {v: k for k, v in renames.items()}
        oldslots = {k: back.get(v, v) for k, v in gotslots.items()}
        for spec in args.park:
            name, a, b = spec.split(":")
            a, b = int(a, 16), int(b, 16)
            pool, after = scan_pool(img, a, b, plt, oldslots)
            with open(os.path.join(args.outdir, "park", name + ".s"), "w") as out:
                emit_code(out, img, a, b, [], pool, after, exports, need)
    nrefs = 0
    late = dyn.strorder(late=True)
    merged = dyn.merged()
    for u, g in gaps.items():
        path = os.path.join(args.outdir, "unit%d.s" % u)
        out = io.StringIO()
        if u == 0:
            names = dyn.strorder()
            for o in sorted(o for o in options if isinstance(o, tuple) and o[0] == "strafter"):
                names.remove(o[1])
                names.insert(names.index(o[2]) + 1, o[1])
            out.write("".join("\t.global %s\n" % n for n in names))
            out.write("".join("\t.hidden A_%08x\n" % v for v in sorted(objlabels)))
        for name, (a, b) in g.items():
            flags = {".text": '"ax",@progbits', ".bss": '"aw",@nobits'}.get(
                name, '"a",@progbits' if name == ".rodata" else '"aw",@progbits')
            top = next((int(o[10:]) for o in options if isinstance(o, str) and o.startswith("textalign-")), 5)
            align = next(k for k in (range(top, -1, -1) if name == ".text" else (2, 1, 0)) if a % (1 << k) == 0)
            sname = name
            if name == ".data" and not any(o[0] == "datakeep" and o[1] <= a and b <= o[2]
                                           for o in options if isinstance(o, tuple)):
                sname = next((o[1] for o in options if isinstance(o, tuple) and o[0] == "dataname"), name)
            out.write('\n\t.section %s,%s\n\t.p2align %d\n' % (sname, flags, align))
            here = (set(v for v in labels[u] if a <= v < b) | set(v for v in exports if a <= v < b)
                    | set(v for v in need if a <= v < b))
            for v in sorted(here & globl):
                out.write("\t.global A_%08x\n\t.hidden A_%08x\n" % (v, v))
            for v in sorted(x for x in here if x in need):
                for n in need[v]:
                    out.write("\t.global %s\n\t.hidden %s\n" % (n, n))
            for v in sorted(x for x in here if x in exports):
                n, typ, size = exports[v]
                out.write("\t.global %s\n\t.type %s,@%s\n\t.size %s,%d\n" % (n, n, typ, n, size))
            marks = sorted(here)
            if name == ".text":
                pool, after = scan_pool(img, a, b, plt, gotslots)
                for o in options:
                    if isinstance(o, str) and o.startswith("gotword:") and a <= int(o.split(":")[1], 16) < b:
                        pool[int(o.split(":")[1], 16)] = o.split(":")[2] + "@GOT"
                nrefs += len(pool)
                emit_code(out, img, a, b, marks, pool, after, exports, need, refs)
            elif name == ".bss":
                cur = a
                for v in marks + [b]:
                    if v > cur:
                        out.write("\t.zero %d\n" % (v - cur))
                        cur = v
                    if v < b:
                        emit_label(out, v, exports, need)
            else:
                emit_bytes(out, img, a, b, marks, refs, exports, need)
        if u == 0:
            out.write('\n\t.section .comment\n\t.byte 0\n\t.section .ident\n\t.byte 0\n')
        text = out.getvalue()
        head = ""
        if u > 0:
            used = set(re.findall(r"[A-Za-z_][A-Za-z0-9_]*", text))
            last = max((i for i, n in enumerate(late) if n in used and n not in merged), default=-1)
            head = "".join("\t.global %s\n" % n for n in late[:last + 1])
        with open(path, "w") as f:
            f.write("! generated by linkso.py from %s, do not edit\n" % os.path.basename(args.binary) + head + text)
    print("%d units, %d pool references, %d data pointers, %d names for objects, %d renamed" % (
        nunits, nrefs, len(refs), len(resolved), len(renames)))


if __name__ == "__main__":
    main()
