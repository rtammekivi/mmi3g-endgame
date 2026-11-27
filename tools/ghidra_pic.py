#!/usr/bin/env python3
import re
import struct
import sys


R_SH_DIR32, R_SH_GLOB_DAT, R_SH_JMP_SLOT, R_SH_RELATIVE = 1, 0xA3, 0xA4, 0xA5


class Elf:
    def __init__(self, path):
        self.data = d = open(path, "rb").read()
        self.entry, phoff = struct.unpack_from("<II", d, 0x18)
        phentsize, phnum = struct.unpack_from("<HH", d, 0x2A)
        self.segs = []
        dyn = None
        for i in range(phnum):
            typ, off, va, _, fsz, msz, flags, _ = struct.unpack_from("<8I", d, phoff + i * phentsize)
            if typ == 1:
                self.segs.append((va, off, fsz, msz, bool(flags & 1)))
            elif typ == 2:
                dyn = (off, fsz)
        tags = {}
        if dyn:
            for i in range(0, dyn[1], 8):
                t, v = struct.unpack_from("<iI", d, dyn[0] + i)
                if t == 0:
                    break
                tags.setdefault(t, v)
        self.got = tags.get(3)
        self.syms = {}
        self.slots = {}
        self.plt = {}
        if 6 not in tags or 5 not in tags:
            return
        strtab, symtab = tags[5], tags[6]
        nsyms = self.u32(tags[4] + 4) if 4 in tags else 0

        def name(i):
            o = self.va2off(strtab + struct.unpack_from("<I", d, self.va2off(symtab + 16 * i))[0])
            return d[o:d.index(b"\0", o)].decode("latin1")

        for i in range(1, nsyms):
            _, value, _, _, _, shndx = struct.unpack_from("<IIIBBH", d, self.va2off(symtab + 16 * i))
            if value and shndx:
                self.syms.setdefault(value, name(i))
        for start, size in ((tags.get(7), tags.get(8, 0)), (tags.get(23), tags.get(2, 0))):
            if start is None:
                continue
            for o in range(self.va2off(start), self.va2off(start) + size, 12):
                off, info, addend = struct.unpack_from("<IIi", d, o)
                typ, sym = info & 0xFF, info >> 8
                if typ == R_SH_RELATIVE:
                    self.slots[off] = ("rel", addend & 0xFFFFFFFF)
                elif typ in (R_SH_DIR32, R_SH_GLOB_DAT, R_SH_JMP_SLOT) and sym:
                    self.slots[off] = ("sym", name(sym))
        if self.got is not None:
            stub = bytes.fromhex("04d0ce002b400900")
            for va, off, fsz, msz, x in self.segs:
                if not x:
                    continue
                i = d.find(stub, off, off + fsz)
                while i >= 0:
                    slot = self.got + struct.unpack_from("<I", d, i + 0x14)[0]
                    if self.slots.get(slot, ("",))[0] == "sym":
                        self.plt[va + i - off] = self.slots[slot][1]
                    i = d.find(stub, i + 2, off + fsz)

    def va2off(self, va):
        for sva, off, fsz, msz, x in self.segs:
            if sva <= va < sva + fsz:
                return off + va - sva
        raise ValueError("unmapped %#x" % va)

    def seg(self, va):
        for s in self.segs:
            if s[0] <= va < s[0] + s[3]:
                return s
        return None

    def u32(self, va):
        s = self.seg(va)
        if not s or va + 4 > s[0] + s[2]:
            return None
        return struct.unpack_from("<I", self.data, s[1] + va - s[0])[0]

    def cstr(self, va):
        s = self.seg(va)
        if not s or va >= s[0] + s[2]:
            return None
        o = s[1] + va - s[0]
        end = self.data.find(b"\0", o, o + 4096)
        if end <= o:
            return None
        raw = self.data[o:end]
        if len(raw) < 2 or any(c < 0x20 and c not in (9, 10, 13) or c > 0x7e for c in raw):
            return None
        return raw.decode("ascii")


def main():
    if len(sys.argv) != 4:
        sys.exit("usage: ghidra_pic.py <binary.so> <in.c> <out.c>")
    binary, src, dst = sys.argv[1:4]
    elf = Elf(binary)
    text = open(src).read()

    funcs = {int(a, 16): n for a, n in re.findall(r"^// ==== ([0-9a-f]+) (\S+)$", text, re.M)}
    base = None
    ge = [a for a, n in funcs.items() if n == "entry"]
    if len(ge) == 1:
        base = ge[0] - elf.entry
    else:
        known = dict(elf.syms)
        known.update(elf.plt)
        byname = {}
        for a, n in known.items():
            byname.setdefault(n, a)
        diffs = [ga - byname[n] for ga, n in funcs.items() if n in byname]
        if diffs:
            base = max(set(diffs), key=diffs.count)
    if base is None:
        sys.exit("%s: cannot derive Ghidra's image base" % src)

    def cquote(s):
        return '"' + s.replace("\\", "\\\\").replace('"', '\\"').replace("\n", "\\n").replace("\t", "\\t") + '"'

    def describe(ga):
        ea = (ga - base) & 0xFFFFFFFF
        if ea in elf.slots:
            kind, v = elf.slots[ea]
            if kind == "sym":
                return "&got_" + v
            name = elf.syms.get(v)
            if name:
                return "&got_" + name
            s = elf.cstr(v)
            return "&got_" + (re.sub(r"\W", "_", s)[:40] if s else "%08x" % (v + base))
        if ea in elf.plt:
            return elf.plt[ea]
        if ga in funcs:
            return funcs[ga]
        if ea in elf.syms:
            return "&" + elf.syms[ea]
        s = elf.cstr(ea)
        if s is not None:
            return cquote(s)
        if elf.seg(ea):
            return "&DAT_%08x" % ga
        return None

    got = elf.got + base if elf.got is not None else None
    stats = {"call": 0, "got": 0}
    known = {}
    TERM = r"(?:\(int\))?&?_?(?:DAT|UNK)_[0-9a-f]+|0x[0-9a-f]+|[A-Za-z_]\w*"
    SUM = r"(?:%s)(?: \+ (?:%s))+" % (TERM, TERM)

    def term(t):
        m = re.fullmatch(r"(\(int\))?(&)?_?(?:DAT|UNK)_([0-9a-f]+)", t)
        if m:
            addr = int(m.group(3), 16)
            if m.group(2):
                return addr
            v = elf.u32(addr - base)
            if v is not None and m.group(1):
                v &= 0xFFFF
                v -= (v & 0x8000) << 1
            return v
        if t.startswith("0x"):
            return int(t, 16)
        if t == "unaff_r12":
            return got
        return known.get(t)

    def total(expr):
        acc = 0
        for t in expr.split(" + "):
            v = term(t)
            if v is None:
                return None
            acc += v
        return acc & 0xFFFFFFFF

    def anchored(expr):
        return any(t.lstrip("(int)").startswith("&") or t == "unaff_r12" for t in expr.split(" + "))

    def data_ref(m):
        expr = m.group(0)
        if not anchored(expr):
            return expr
        v = total(expr)
        r = describe(v) if v is not None else None
        if r is None:
            return expr
        stats["got"] += 1
        return r

    def call(m):
        v = total(m.group(1))
        r = describe(v) if v is not None else None
        if r is None:
            return m.group(0)
        stats["call"] += 1
        return r.lstrip("&")

    def pointee(addr):
        slot = elf.slots.get((addr - base) & 0xFFFFFFFF)
        if not slot:
            return None
        if slot[0] == "sym":
            return "&" + slot[1]
        return describe((slot[1] + base) & 0xFFFFFFFF)

    def ptr_call(m):
        r = pointee(int(m.group(1), 16))
        if r is None:
            return m.group(0)
        stats["call"] += 1
        return r.lstrip("&")

    def ptr_ref(m):
        r = pointee(int(m.group(1), 16))
        if r is None:
            return m.group(0)
        stats["got"] += 1
        return r

    out = []
    for line in text.splitlines(keepends=True):
        line = re.sub(r"\(\*\(code \*\)PTR_(?:FUN|LAB|DAT)_([0-9a-f]{8})\)", ptr_call, line)
        line = re.sub(r"\bPTR_(?:FUN|LAB|DAT)_([0-9a-f]{8})\b", ptr_ref, line)
        if line.startswith("// ==== "):
            known.clear()
        line = re.sub(r"\(\*\(code \*\)\((%s)\)\)" % SUM, call, line)
        line = re.sub(SUM, data_ref, line)
        m = re.match(r"\s*(\w+) = ([^;]*);\s*$", line)
        if m:
            known.pop(m.group(1), None)
            if re.fullmatch(r"(?:%s)(?: \+ (?:%s))*" % (TERM, TERM), m.group(2)) and not anchored(m.group(2)):
                v = total(m.group(2))
                if v is not None:
                    known[m.group(1)] = v
        out.append(line)

    open(dst, "w").write("".join(out))
    print("%s: base %#x, %d calls, %d GOT refs resolved" % (dst, base, stats["call"], stats["got"]))


if __name__ == "__main__":
    main()
