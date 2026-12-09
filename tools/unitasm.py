#!/usr/bin/env python3
"""Write parts of a non-PIC QNX executable as assembly, for objects or functions not yet built from C.

unitasm.py unit <original> <units file> <unit> <out.s>: one translation unit's sections from the `unit` line's
address ranges (`.ident` by offset into the original's section), with a `.global` label for each `global` line
inside them and the compiler's `.ident` string in `.comment`.
unitasm.py park <original> <parked file> <outdir>: <outdir>/<function>.s per `<function> <start> <end>` line, a body
for tools/splicefn.py.

Bytes stay raw except words that name an import: pool words loaded by `mov.l @(disp,pc)` and aligned data words
holding a PLT entry or an address inside a copy-relocated object become `.long <symbol>`, so ld makes the same PLT
entries and copy relocations."""
import struct
import sys

IDENT = {
    "-gcc=3.4": "GCC: (GNU) 3.4.4",
    "-gcc=nto2.95": "GCC: (GNU) 2.95.3qnx-nto.20030930 20010315 (release)",
    "-gcc=2.95": "GCC: (GNU) 2.95.3",
}
DIRECTIVE = {".text": "\t.text", ".rodata": "\t.section .rodata", ".data": "\t.data", ".bss": "\t.section .bss",
             ".ident": "\t.section .ident"}
ALIGN = {".text": 5, ".rodata": 3, ".data": 2, ".bss": 3, ".ident": 0}


class Image:
    def __init__(self, path):
        d = self.d = open(path, "rb").read()
        shoff, = struct.unpack_from("<I", d, 0x20)
        shnum, shstr = struct.unpack_from("<HH", d, 0x30)
        sh = [struct.unpack_from("<10I", d, shoff + 40 * i) for i in range(shnum)]
        name = lambda n: d[sh[shstr][4] + n:d.index(b"\0", sh[shstr][4] + n)].decode()
        self.secs = {name(h[0]): h for h in sh}
        dynsym, dynstr = self.secs[".dynsym"], self.secs[".dynstr"]
        syms = []
        for i in range(dynsym[5] // 16):
            nm, val, size, info, _, shndx = struct.unpack_from("<IIIBBH", d, dynsym[4] + 16 * i)
            syms.append((d[dynstr[4] + nm:d.index(b"\0", dynstr[4] + nm)].decode(), val, size, info, shndx))
        self.plt = {val: n for n, val, _, info, shndx in syms if shndx == 0 and info & 15 == 2 and val}
        self.copies = []
        rela = self.secs.get(".rela.bss")
        for i in range(rela[5] // 12 if rela else 0):
            _, info, _ = struct.unpack_from("<IIi", d, rela[4] + 12 * i)
            if info & 0xFF == 162:
                n, val, size = syms[info >> 8][:3]
                self.copies.append((val, size, n))

    def offset(self, addr):
        for h in self.secs.values():
            if h[1] == 1 and h[3] <= addr < h[3] + h[5]:
                return h[4] + addr - h[3]
        sys.exit("%#x is not in a section with contents" % addr)

    def half(self, addr):
        return struct.unpack_from("<H", self.d, self.offset(addr))[0]

    def word(self, addr):
        return struct.unpack_from("<I", self.d, self.offset(addr))[0]

    def symbolic(self, v):
        if v in self.plt:
            return self.plt[v]
        for a, size, n in self.copies:
            if a <= v < a + size:
                return n if v == a else "%s+%d" % (n, v - a)
        return None


def pool_words(img, start, end):
    words = set()
    for a in range(start, end, 2):
        op = img.half(a)
        if op >> 12 == 0xD:
            t = (a & ~3) + 4 + (op & 0xFF) * 4
            if start <= t <= end - 4:
                words.add(t)
    return words


def emit(img, start, end, code, labels=None):
    labels = labels or {}
    words = pool_words(img, start, end) if code else {a for a in range((start + 3) & ~3, end - 3, 4)}
    out, run = [], []

    def flush():
        if run:
            kind = ".short" if code else ".byte"
            out.extend("\t%s %s" % (kind, ",".join(run[i:i + 8])) for i in range(0, len(run), 8))
            run.clear()

    a = start
    while a < end:
        if a in labels:
            flush()
            out.extend(labels[a])
        sym = img.symbolic(img.word(a)) if a in words else None
        if sym:
            flush()
            out.append("\t.long %s" % sym)
            a += 4
        elif code:
            run.append("0x%04x" % img.half(a))
            a += 2
        else:
            run.append("0x%02x" % img.d[img.offset(a)])
            a += 1
    flush()
    return out


def read_lines(path):
    for line in open(path):
        p = line.split("#", 1)[0].split()
        if p:
            yield p


def unit(img, units, name, out):
    globals_, spec = [], None
    for p in read_lines(units):
        if p[0] == "unit" and p[1] == name:
            spec = p
        elif p[0] == "global":
            globals_.append((int(p[2], 16), p[1], p[3] if len(p) > 3 else None))
    if spec is None:
        sys.exit("%s: no unit %s" % (units, name))
    ranges = [f.split("=", 1) for f in spec[3:] if f.startswith(".")]
    flags = [f for f in spec[3:] if not f.startswith(".")]
    lines = []
    for sec, span in ranges:
        start, end = (int(x, 16) for x in span.split("-"))
        lines.append(DIRECTIVE[sec])
        lines.append("\t.p2align %d" % min(ALIGN[sec], (start & -start).bit_length() - 1 if start else 5))
        if sec == ".bss":
            lines.append("\t.space %d" % (end - start))
            continue
        if sec == ".ident":
            off = img.secs[".ident"][4]
            lines.extend("\t.byte %s" % ",".join("0x%02x" % b for b in img.d[off + a:off + min(a + 8, end)])
                         for a in range(start, end, 8))
            continue
        labels = {}
        for a, n, size in globals_:
            if start <= a < end:
                labels.setdefault(a, []).extend(["\t.global %s" % n, "%s:" % n])
                if size:
                    kind = "function" if sec == ".text" else "object"
                    labels[a].extend(["\t.type %s,@%s" % (n, kind), "\t.size %s,%s" % (n, size)])
        lines.extend(emit(img, start, end, sec == ".text", labels))
    ident = [IDENT[f] for f in flags if f in IDENT]
    if ident:
        lines.append('\t.ident "%s"' % ident[0])
    open(out, "w").write("\n".join(lines) + "\n")


def park(img, parked, outdir):
    for p in read_lines(parked):
        name, start, end = p[0], int(p[1], 16), int(p[2], 16)
        open("%s/%s.s" % (outdir, name), "w").write("\n".join(emit(img, start, end, True)) + "\n")


def main():
    usage = "usage: unitasm.py unit <original> <units> <unit> <out.s> | park <original> <parked> <outdir>"
    if len(sys.argv) == 6 and sys.argv[1] == "unit":
        unit(Image(sys.argv[2]), sys.argv[3], sys.argv[4], sys.argv[5])
    elif len(sys.argv) == 5 and sys.argv[1] == "park":
        park(Image(sys.argv[2]), sys.argv[3], sys.argv[4])
    else:
        sys.exit(usage)


if __name__ == "__main__":
    main()
