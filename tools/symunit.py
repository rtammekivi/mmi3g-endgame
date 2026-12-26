#!/usr/bin/env python3
"""Assembly for one object of an unstripped executable that was linked with -ffunction-sections and --gc-sections.
Without compiled assembly the whole object comes from the executable; with it (GCC's -S output of the object's
source), only the functions and literals the source does not have yet are added, each where the executable has it.
The units file lists the objects in link order with the start of their .text, .rodata, .data and .bss."""
import argparse
import re
import struct
import subprocess
import sys

SECS = (".text", ".rodata", ".data", ".bss")


class Exe:
    def __init__(self, path):
        self.d = d = open(path, "rb").read()
        shoff, = struct.unpack_from("<I", d, 0x20)
        num, strndx = struct.unpack_from("<HH", d, 0x30)
        raw = [struct.unpack_from("<10I", d, shoff + 40 * i) for i in range(num)]
        name = lambda tab, o: d[tab + o:d.index(b"\0", tab + o)].decode()
        self.secs = [(name(raw[strndx][4], s[0]),) + s[1:] for s in raw]
        self.syms = self.symbols(".symtab")
        self.dyn = self.symbols(".dynsym")
        self.plt = {v: n for n, v, _, _, sec in self.dyn if sec == 0 and v}

    def section(self, name):
        return next(s for s in self.secs if s[0] == name)

    def symbols(self, tab):
        s = self.section(tab)
        strtab = self.secs[s[6]][4]
        out = []
        for i in range(s[5] // 16):
            n, v, size, info, _, sec = struct.unpack_from("<IIIBBH", self.d, s[4] + 16 * i)
            out.append((self.d[strtab + n:self.d.index(b"\0", strtab + n)].decode(), v, size, info, sec))
        return out

    def get(self, a, n):
        for s in self.secs:
            if s[2] & 2 and s[1] != 8 and s[3] <= a < s[3] + s[5]:
                return self.d[s[4] + a - s[3]:s[4] + a - s[3] + n]
        return bytes(n)

    def word(self, a):
        return struct.unpack("<I", self.get(a, 4))[0]


class Unit:
    def __init__(self, exe, path, name):
        rows = [l.split() for l in open(path) if l.strip() and l[0] != "#"]
        rows = [(r[0], [int(x, 16) for x in r[1:]]) for r in rows]
        k = next(i for i, r in enumerate(rows) if r[0] == name)
        self.exe = exe
        self.name = name
        self.first = k == 0
        self.span = {s: (a, b) for s, a, b in zip(SECS, rows[k][1], rows[k + 1][1])}
        self.lo, self.hi = exe.section(".interp")[3], exe.section(".bss")[3] + exe.section(".bss")[5]
        self.funcs = []
        self.objs = []
        self.at = {}
        self.inside = []
        for n, v, size, info, sec in exe.syms:
            if sec in (0, 0xFFF1) or not n or info & 15 > 2:
                continue
            mine = any(a <= v < b for a, b in self.span.values())
            if info >> 4 == 0 and not mine:
                continue
            self.at.setdefault(v, n)
            if info & 15 == 1:
                self.inside.append((v, v + size, n))
            if mine and info & 15 == 2:
                self.funcs.append((v, size, n, info >> 4))
            elif mine and info & 15 == 1:
                self.objs.append((v, size, n, info >> 4))
        self.funcs.sort()
        self.objs.sort()
        self.lits = {}
        self.wanted = set()
        self.literals()

    def literals(self):
        a, b = self.span[".rodata"]
        taken = {}
        for v, size, n, _ in self.objs:
            if a <= v < b:
                taken[v] = size
        refs = set()
        for lo, hi in (self.span[".text"], self.span[".data"]):
            for w in range((lo + 3) & ~3, hi - 3, 4):
                refs.add(self.exe.word(w))
        p = a
        while p < b:
            if p in taken:
                p = (p + taken[p] + 3) & ~3
                continue
            end = min([t for t in taken if t > p] + [b])
            raw = self.exe.get(p, end - p)
            q = raw.find(b"\0")
            text = raw[:q]
            if 0 <= q and (text or p in refs) and all(32 <= c < 127 or c in (9, 10, 13, 27) for c in text):
                n = q + 1
            else:
                n = 4
            self.lits[p] = raw[:n]
            p = (p + n + 3) & ~3

    def ref(self, v):
        if v in self.at:
            return self.at[v]
        if v in self.exe.plt:
            return self.exe.plt[v]
        if v in self.lits:
            return ".Lfw%08x" % v
        for a, b, n in self.inside:
            if a < v < b:
                return "%s+%d" % (n, v - a)
        return None

    def data(self, a, n, code=False):
        out = []
        raw = []

        def flush():
            for i in range(0, len(raw), 16):
                out.append("\t.byte\t" + ",".join("0x%02x" % c for c in raw[i:i + 16]))
            raw.clear()
        e = a + n
        while a < e:
            if a % 4 == 0 and a + 4 <= e:
                v = self.exe.word(a)
                r = self.ref(v) if self.lo <= v < self.hi else None
                if r:
                    flush()
                    out.append("\t.long\t" + r)
                    a += 4
                    continue
                if self.lo <= v < self.hi:
                    sys.stderr.write("%s: %08x: no name for %08x\n" % (self.name, a, v))
            raw += self.exe.get(a, 1)
            a += 1
        flush()
        return out

    def label(self, n, kind, size, bind):
        out = []
        if bind == 1:
            out.append("\t.global\t" + n)
        elif bind == 2:
            out.append("\t.weak\t" + n)
        return out + ["\t.type\t%s, @%s" % (n, kind), "\t.size\t%s, %d" % (n, size), n + ":"]

    def literal(self, a):
        return ['\t.section\t.rodata', "\t.align 2", ".Lfw%08x:" % a] + self.data(a, len(self.lits[a]))

    def function(self, f):
        a, size, n, bind = f
        sec = ".gnu.linkonce.t." if bind == 2 else ".text."
        out = ['\t.section\t%s%s,"ax",@progbits' % (sec, n), "\t.align %d" % (2 if a % 4 == 0 else 1)]
        out += self.label(n, "function", size, bind) + self.data(a, size, True)
        for kind in ("I", "D"):
            if n.startswith("_GLOBAL__%s_" % kind):
                out += ['\t.section\t.%s,"aw",@progbits' % ("ctors" if kind == "I" else "dtors"), "\t.align 2",
                        "\t.long\t" + n]
        return out

    def object(self, o):
        a, size, n, bind = o
        sec = next(s for s, (lo, hi) in self.span.items() if lo <= a < hi)
        flags = {".rodata": '"a",@progbits', ".data": '"aw",@progbits', ".bss": '"aw",@nobits'}[sec]
        if bind == 2:
            sec = ".gnu.linkonce.%s.%s" % (sec[1], n)
        align = next(k for k in (2, 1, 0) if a % (1 << k) == 0)
        out = ["\t.section\t%s,%s" % (sec, flags), "\t.align %d" % align]
        out += self.label(n, "object", size, bind)
        return out + (["\t.zero\t%d" % size] if ".bss" in sec else self.data(a, size))

    def everything(self):
        out = ['\t.file\t"%s"' % self.name]
        items = [(o[0], self.object(o)) for o in self.objs] + [(a, self.literal(a)) for a in self.lits]
        items += [(f[0], self.function(f)) for f in self.funcs]
        for _, lines in sorted(items):
            out += lines
        return out


ESC = {"n": 10, "t": 9, "r": 13, "b": 8, "f": 12, '"': 34, "\\": 92}


def unquote(s):
    out = bytearray()
    i = 0
    while i < len(s):
        if s[i] == "\\":
            m = re.match(r"[0-7]{1,3}", s[i + 1:])
            if m:
                out.append(int(m.group(0), 8) & 255)
                i += 1 + len(m.group(0))
            else:
                out.append(ESC[s[i + 1]])
                i += 2
        else:
            out.append(ord(s[i]))
            i += 1
    return bytes(out)


def items_of(text):
    """GCC output as items: [kind, name, section line, lines, bytes of a literal]."""
    out = []
    sec = "\t.text"
    pending = []
    cur = None
    for l in text.splitlines():
        if l.startswith("\t.set\t."):
            out.append(["set", "", l, [], b""])
            continue
        if re.match(r"\t\.(section|text|data|bss)\b", l):
            sec = l
            pending = [p for p in pending if re.match(r"\t\.(global|weak)\b", p)]
            cur = None
            if re.match(r"\t\.section\t\.[cd]tors", l):
                cur = next((i for i in reversed(out) if i[0] == "func"), None)
                if cur is None:
                    cur = ["set", "", l, [], b""]
                    out.append(cur)
                else:
                    cur[3].append(l)
            continue
        if cur is not None and cur[0] == "func" and cur[2] == sec:
            cur[3].append(l)
            if l.startswith("\t.size\t"):
                cur = None
            continue
        if (".ctors" in sec or ".dtors" in sec) and not re.match(r"\t\.(local|comm)\t", l):
            cur[3].append(l)
            continue
        m = re.match(r"\t\.comm\t([^,]+),(\d+),(\d+)", l)
        if m:
            local = [p for p in pending if p.startswith("\t.local")]
            align = max(0, int(m.group(3)).bit_length() - 1)
            out.append(["obj", m.group(1), "\t.section\t.bss", ([] if local else ["\t.global\t" + m.group(1)]) + [
                "\t.align %d" % align, "\t.type\t%s, @object" % m.group(1), "\t.size\t%s, %s" % m.group(1, 2),
                m.group(1) + ":", "\t.zero\t" + m.group(2)], b""])
            pending = []
            continue
        m = re.match(r"([\w.$]+):", l)
        if m:
            kind = "lit" if re.match(r"\.LC\d+|.*__\.\d+$", m.group(1)) else \
                "func" if re.match(r"\t\.section\t\.(text|gnu\.linkonce\.t)\.", sec) else "obj"
            cur = [kind, m.group(1), sec, pending + [l], b""]
            pending = []
            out.append(cur)
            continue
        if re.match(r"\t\.(align|global|weak|type|size|local|hidden|file|ml|little|ident|set)\b", l) or cur is None:
            pending.append(l)
            continue
        cur[3].append(l)
        m = re.match(r'\t\.(string|ascii)\t"(.*)"$', l)
        if m:
            cur[4] += unquote(m.group(2)) + (b"\0" if m.group(1) == "string" else b"")
        elif re.match(r"\t\.(long|word|short|byte)\t[-0-9]", l):
            n = {"l": 4, "w": 2, "s": 2, "b": 1}[l[2]]
            cur[4] += (int(l.split()[1], 0) & (1 << 8 * n) - 1).to_bytes(n, "little")
        elif re.match(r"\t\.zero\t", l):
            cur[4] += bytes(int(l.split()[1]))
    return out


def merge(unit, text):
    items = items_of(text)
    here = {}
    for i in items:
        if i[0] in ("func", "obj"):
            here.setdefault(i[1], i)
    place = [(0, [i[2]] + i[3]) for i in items if i[0] == "set"]
    for f in unit.funcs:
        i = here.get(f[2])
        place.append((f[0], [i[2]] + i[3] if i else unit.function(f)))
    for o in unit.objs:
        i = here.get(o[2])
        place.append((o[0], [i[2]] + i[3] if i else unit.object(o)))
    noobj = [o[2] for o in unit.objs if o[2] not in here]
    free = sorted(unit.lits)
    for i in items:
        if i[0] != "lit":
            continue
        k = next((a for a in free if i[4] and unit.lits[a] == i[4][:len(unit.lits[a])]
                  and unit.exe.get(a, len(i[4])) == i[4]), None)
        if k is None:
            sys.stderr.write("%s: %s %r is not in the executable\n" % (unit.name, i[1], i[4][:60]))
            place.append((1 << 32, [i[2]] + i[3]))
            continue
        free = [a for a in free if not k <= a < k + len(i[4])]
        place.append((k, [i[2]] + i[3]))
    left = len(free)
    place += [(a, unit.literal(a)) for a in free]
    out = ['\t.file\t"%s"' % unit.name]
    for a, lines in sorted(place, key=lambda p: p[0]):
        out += lines
    missing = [f[2] for f in unit.funcs if f[2] not in here]
    text = "\n".join(out)
    byaddr = {}
    for a, lines in place:
        for l in lines:
            m = re.match(r"(\.LC\d+|[\w.$]*__\.\d+):", l)
            if m:
                byaddr[a] = m.group(1)
    text = re.sub(r"\.Lfw([0-9a-f]{8})\b(?!:)", lambda m: byaddr.get(int(m.group(1), 16), m.group(0)), text)
    print("%s: %d of %d functions from source, %d literals from the firmware%s%s" % (
        unit.name, len(unit.funcs) - len(missing), len(unit.funcs), left,
        "; asm: " + " ".join(missing) if missing else "", "; data: " + " ".join(noobj) if noobj else ""))
    return text.split("\n")


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("exe")
    ap.add_argument("units")
    ap.add_argument("name")
    ap.add_argument("compiled", nargs="?")
    ap.add_argument("-o", dest="out", required=True)
    args = ap.parse_args()
    exe = Exe(args.exe)
    unit = Unit(exe, args.units, args.name)
    if args.compiled:
        out = merge(unit, open(args.compiled).read())
    else:
        out = unit.everything()
        print("%s: 0 of %d functions from source" % (unit.name, len(unit.funcs)))
    if unit.first:
        skip = ("_DYNAMIC", "__bss_start", "_edata", "_end", "_init", "_fini", "_btext", "MsgSendv", "fwrite")
        out[1:1] = ["\t.global\t" + n for n, _, _, info, _ in reversed(exe.dyn) if n and n not in skip]
    open(args.out, "w").write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
