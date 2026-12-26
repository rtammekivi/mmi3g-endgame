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


def chunks(lines):
    """GCC output cut behind each function's .size line."""
    out = [[]]
    infunc = False
    for l in lines:
        out[-1].append(l)
        if re.match(r"\t\.section\t\.(text|gnu\.linkonce\.t)\.", l):
            infunc = True
        elif infunc and l.startswith("\t.size\t"):
            infunc = False
            out.append([])
    return out


def literals_of(chunk):
    """The unnamed .rodata items of a chunk: [line index of the .align or label, bytes]."""
    out = []
    ro = False
    start = None
    for i, l in enumerate(chunk):
        if l.startswith("\t.section\t"):
            ro = re.match(r"\t\.section\t\.rodata(\s|,|$)", l) is not None
            continue
        if re.match(r"\t\.(text|data|bss)\b", l):
            ro = False
        if not ro:
            continue
        if l.startswith("\t.align"):
            start = i
        m = re.match(r"(\.LC\d+|[\w.$]+\.\d+):", l)
        if m:
            out.append([start if start is not None and start >= i - 4 else i, b""])
            start = None
            continue
        if l.endswith(":"):
            out.append(None)
        m = re.match(r'\t\.(string|ascii)\t"(.*)"$', l)
        if out and out[-1] is not None:
            if m:
                out[-1][1] += unquote(m.group(2)) + (b"\0" if m.group(1) == "string" else b"")
            elif l.startswith("\t.long\t"):
                try:
                    out[-1][1] += struct.pack("<I", int(l.split()[1], 0) & 0xFFFFFFFF)
                except ValueError:
                    out[-1] = None
    return [x for x in out if x]


def merge(unit, text):
    lines = text.splitlines()
    parts = chunks(lines)
    have = {}
    for i, p in enumerate(parts):
        for l in p:
            m = re.match(r"\t\.section\t\.(?:text|gnu\.linkonce\.t)\.([^,]+)", l)
            if m:
                have[m.group(1)] = i
    funcs = {f[2]: f for f in unit.funcs}
    missing = [f for f in unit.funcs if f[2] not in have]
    out = []
    fw = sorted(unit.lits)
    pos = 0
    left = 0
    last = 0
    pending = list(missing)

    def fill(upto):
        nonlocal pos, left
        res = []
        while pos < len(fw) and fw[pos] < upto:
            res += unit.literal(fw[pos])
            left += 1
            pos += 1
        return res

    def asm(f):
        want = [unit.exe.word(w) for w in range((f[0] + 3) & ~3, f[0] + f[1] - 3, 4)]
        want = [w for w in want if w in unit.lits and w >= (fw[pos] if pos < len(fw) else 1 << 32)]
        return (fill(max(want) + 1) if want else []) + unit.function(f)

    for p in parts:
        name = next((m.group(1) for l in p for m in [re.match(r"\t\.section\t\.(?:text|gnu\.linkonce\.t)\.([^,]+)", l)] if m), None)
        if name in funcs:
            if funcs[name][0] < last:
                sys.stderr.write("%s: %s is out of order\n" % (unit.name, name))
            last = funcs[name][0]
        res = []
        if name in funcs:
            while pending and pending[0][0] < funcs[name][0]:
                res += asm(pending.pop(0))
        add = {}
        for i, data in literals_of(p):
            k = next((k for k in range(pos, len(fw)) if unit.lits[fw[k]] == data[:len(unit.lits[fw[k]])] and data), None)
            if k is None:
                sys.stderr.write("%s: %s: literal %r is not next in the executable\n" % (unit.name, name, data[:60]))
                continue
            add[i] = fill(fw[k])
            pos = k + 1
            covered = fw[k] + len(data)
            while pos < len(fw) and fw[pos] < covered:
                pos += 1
        for i, l in enumerate(p):
            if add.get(i):
                res += add[i]
            res.append(l)
        out += res
    while pending:
        out += asm(pending.pop(0))
    out += fill(1 << 32)
    extra = [n for n in have if n not in funcs and n not in unit.at.values()]
    print("%s: %d of %d functions from source, %d literals from the firmware%s" % (
        unit.name, len(unit.funcs) - len(missing), len(unit.funcs), left,
        "; asm: " + " ".join(f[2] for f in missing) if missing else ""))
    return out, extra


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
        out, _ = merge(unit, open(args.compiled).read())
    else:
        out = unit.everything()
        print("%s: 0 of %d functions from source" % (unit.name, len(unit.funcs)))
    if unit.first:
        skip = ("_DYNAMIC", "__bss_start", "_edata", "_end", "_init", "_fini", "_btext", "MsgSendv", "fwrite")
        out[1:1] = ["\t.global\t" + n for n, _, _, info, _ in reversed(exe.dyn) if n and n not in skip]
    open(args.out, "w").write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
