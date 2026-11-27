#!/usr/bin/env python3
"""Checked-in assembly for the parts of a firmware binary not built from C: `split` writes it from an asmtree gen
directory, one file per function plus data files; `gen` turns it back into a gen directory for `asmtree.py build`."""
import argparse
import bisect
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(__file__))
from asmtree import disassemble, load_bodies, load_layout, quote, segments, sym

ADDR_NAME = re.compile(r"^(FUN|d|s)_([0-9a-f]{8})$")
DATA_FILE_LINES = 4000


def covered_spans(config):
    spans = []
    for line in open(config):
        p = line.split("#", 1)[0].split()
        if p and p[0] == "object":
            for a, b in zip(p[3::3], p[4::3]):
                if int(b, 16) > int(a, 16):
                    spans.append((int(a, 16), int(b, 16)))
    return sorted(spans)


def subtract(a, b, spans):
    out, cur = [], a
    for sa, sb in spans:
        if sb <= cur or sa >= b:
            continue
        if sa > cur:
            out.append((cur, sa))
        cur = max(cur, sb)
    if cur < b:
        out.append((cur, b))
    return out


def emit_data(out, blob, base, a, b, names):
    i = a
    while i < b:
        if i % 4 == 0 and i + 4 <= b:
            v = struct.unpack_from("<I", blob, i - base)[0]
            out.append("\t.%s %s\t! %08x\n" % ("long" if a % 4 == 0 else "ualong", names.get(v, "0x%08x" % v), i))
            i += 4
        else:
            j = min(b, (i + 4) & ~3)
            out.append("\t.byte %s\t! %08x\n" % (",".join("0x%02x" % c for c in blob[i - base:j - base]), i))
            i = j


def emit(out, blob, base, a, b, kind, label, names, dis, x, entries):
    out.append('\n\t.section .r%08x,"%s"\n' % (a, "ax" if x else "aw"))
    if kind == "code":
        for i in range(a, b, 2):
            if i in entries:
                n = entries[i]
                out.append("\t.global %s\n\t.type %s,@function\n%s:\n" % (n, n, n))
            w = struct.unpack_from("<H", blob, i - base)[0]
            out.append("\t.short 0x%04x\t! %08x %s\n" % (w, i, dis.get(i, "")))
        return
    if label:
        out.append("\t.global %s\n%s:\n" % (label, label))
    if kind == "str":
        out.append("\t.ascii %s\n\t.byte 0\n" % quote(blob[a - base:b - base - 1]))
    else:
        emit_data(out, blob, base, a, b, names)


class Windowed:
    SIZE = 0x100000

    def __init__(self, blob, base, lo, hi):
        self.blob, self.base, self.lo, self.hi = blob, base, lo, hi
        self.start, self.dis = None, {}

    def get(self, a, default):
        if self.start is None or not self.start <= a < self.start + self.SIZE:
            self.start = max(self.lo, a & ~1)
            end = min(self.hi, self.start + self.SIZE + 0x400)
            self.dis = disassemble(self.blob[self.start - self.base:end - self.base], self.start)
        return self.dis.get(a, default)


def split(gendir, bodies, config, outdir):
    head = open(os.path.join(gendir, "layout.txt")).readline().split()
    d = open(head[1], "rb").read()
    parts, regions, slots = load_layout(gendir)
    xs = {i: x for i, (_, _, _, x) in enumerate(segments(d))}
    spans = covered_spans(config)
    slot_at = {}
    for name, (label, a, b) in slots.items():
        if not name.startswith(("s_", "d_")):
            slot_at[a] = (b, name)
    entries, used = {}, set()
    for entry, name in sorted(load_bodies(bodies)[0]):
        entries[entry] = sym(name, used) or sym("%s_%08x" % (name, entry), used)
    names = {e: n if ADDR_NAME.match(n) else "FUN_%08x" % e for e, n in entries.items()}
    for name, (label, a, b) in slots.items():
        if label != "tail" and name.startswith(("s_", "d_")):
            names.setdefault(a, name)
    os.makedirs(outdir, exist_ok=True)
    manifest = []
    nfiles = 0
    for label, off, base, size in parts:
        blob = d[off:off + size]
        x = label != "tail" and xs.get(int(label[3:]) if label.startswith("seg") else -1, False)
        manifest.append("part %s %x %x %x\n" % (label, off, base, size))
        pdir = os.path.join(outdir, label)
        os.makedirs(pdir, exist_ok=True)
        rs = regions[label]
        code = [(a, b) for a, b, k in rs if k == "code"]
        dis = Windowed(blob, base, code[0][0], code[-1][1]) if code else {}
        files = []
        cur, cur_name, cur_end = None, None, None
        for a, b, kind in rs:
            if a in slot_at:
                cur_end, cur_name = slot_at[a]
                cur = []
                files.append((cur_name, cur))
            elif cur_end is not None and a >= cur_end:
                cur_end, cur_name = None, None
                cur = []
                files.append((None, cur))
            elif cur is None or (cur_end is None and sum((pb - pa) // 4 + 4 for pa, pb, _, _ in cur) >= DATA_FILE_LINES):
                cur = []
                files.append((None, cur))
            for pa, pb in subtract(a, b, spans):
                lab = None
                if pa == a:
                    if kind == "str":
                        lab = "s_%08x" % a
                    elif kind == "data" and label != "tail":
                        lab = "d_%08x" % a
                cur.append((pa, pb, kind, lab))
        chunks = [(name, rl) for name, rl in files if rl]
        for name, rl in chunks:
            if name is None:
                kinds = {k for _, _, k, _ in rl}
                name = "%s_%08x" % ("code" if "code" in kinds else "data", rl[0][0])
            out = []
            for pa, pb, kind, lab in rl:
                emit(out, blob, base, pa, pb, kind, lab, names, dis, x, entries)
            open(os.path.join(pdir, name + ".S"), "w").write("".join(out).lstrip("\n"))
            nfiles += 1
    open(os.path.join(outdir, "parts.txt"), "w").write("".join(manifest))
    print("%d files" % nfiles)


SECTION = re.compile(r'\t\.section \.r([0-9a-f]{8}),')


def gen(srcdir, gendir, image):
    os.makedirs(gendir, exist_ok=True)
    parts = [l.split()[1:] for l in open(os.path.join(srcdir, "parts.txt")) if l.startswith("part ")]
    layout = ["binary %s asm\n" % os.path.abspath(image)]
    defined, referenced = set(), set()
    texts = {}
    for label, off, base, size in parts:
        layout.append("part %s %s %s %s\n" % (label, off, base, size))
        pdir = os.path.join(srcdir, label)
        regions = []
        for fn in os.listdir(pdir):
            if not fn.endswith(".S"):
                continue
            text = open(os.path.join(pdir, fn)).read()
            starts = [m.start() for m in SECTION.finditer(text)]
            for k, s in enumerate(starts):
                body = text[s:starts[k + 1] if k + 1 < len(starts) else len(text)]
                regions.append((int(body[12:20], 16), body))
        regions.sort()
        out = []
        for a, body in regions:
            kind = "code" if "\t.short " in body else "str" if "\t.ascii " in body else "data"
            n = region_size(body)
            defined.update(re.findall(r"^(\w+):", body, re.M))
            referenced.update(re.findall(r"^\t\.u?a?long ((?:FUN|d|s)_[0-9a-f]{8})\b", body, re.M))
            layout.append("region %s %x %x %s\n" % (label, a, a + n, kind))
            out.append(body if body.endswith("\n") else body + "\n")
        texts[label] = out
    sets = ["\t.global %s\n\t.set %s, 0x%s\n" % (n, n, ADDR_NAME.match(n).group(2))
            for n in sorted(referenced - defined)]
    for label, *_ in parts:
        with open(os.path.join(gendir, label + ".S"), "w") as f:
            if label == parts[0][0]:
                f.writelines(sets)
            f.writelines(texts[label])
    open(os.path.join(gendir, "layout.txt"), "w").writelines(layout)


def merged_spans(spans):
    starts, ends = [], []
    for a, b in spans:
        if ends and a <= ends[-1]:
            ends[-1] = max(ends[-1], b)
        else:
            starts.append(a)
            ends.append(b)
    return starts, ends


def coverage(a, b, starts, ends):
    if b <= a:
        return "all"
    i = bisect.bisect_right(starts, a) - 1
    if i >= 0 and ends[i] > a:
        return "all" if ends[i] >= b else "part"
    return "part" if i + 1 < len(starts) and starts[i + 1] < b else "none"


def prune(srcdir, config):
    starts, ends = merged_spans(covered_spans(config))
    removed = 0
    for label in sorted(os.listdir(srcdir)):
        pdir = os.path.join(srcdir, label)
        if not os.path.isdir(pdir):
            continue
        for fn in sorted(os.listdir(pdir)):
            path = os.path.join(pdir, fn)
            text = open(path).read()
            offs = [m.start() for m in SECTION.finditer(text)]
            keep = [text[:offs[0]]] if offs else [text]
            for k, st in enumerate(offs):
                body = text[st:offs[k + 1] if k + 1 < len(offs) else len(text)]
                a = int(body[12:20], 16)
                c = coverage(a, a + region_size(body), starts, ends)
                if c == "all":
                    continue
                if c == "part":
                    print("%s: region %08x partly built from source" % (path, a))
                keep.append(body)
            new = "".join(keep).strip("\n")
            if not new:
                os.remove(path)
                removed += 1
            elif new + "\n" != text:
                open(path, "w").write(new + "\n")
    print("%d files removed" % removed)


SIZE_PREFIX = (("\t.short ", 2), ("\t.long ", 4), ("\t.ualong ", 4), ("\t.global ", 0), ("\t.type ", 0),
               ("\t.section ", 0))


def region_size(body):
    n = 0
    for line in body.splitlines():
        for pre, k in SIZE_PREFIX:
            if line.startswith(pre):
                n += k
                break
        else:
            p = line.split("!", 1)[0].split()
            if not p or p[0].endswith(":"):
                continue
            if p[0] == ".short":
                n += 2
            elif p[0] in (".long", ".ualong"):
                n += 4
            elif p[0] == ".byte":
                n += len(p[1].split(","))
            elif p[0] == ".ascii":
                n += len(eval_ascii(line))
    return n


def eval_ascii(line):
    from asmtree import unquote
    return unquote(line.split(".ascii ", 1)[1].strip())


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    sub = ap.add_subparsers(dest="cmd", required=True)
    s = sub.add_parser("split")
    s.add_argument("gendir")
    s.add_argument("bodies")
    s.add_argument("config", help="link description whose object lines are the parts built from source")
    s.add_argument("outdir")
    g = sub.add_parser("gen")
    g.add_argument("srcdir")
    g.add_argument("gendir")
    g.add_argument("image", help="where asmtree.py build will write the image")
    r = sub.add_parser("prune", help="drop regions the link description's objects cover, files left empty too")
    r.add_argument("srcdir")
    r.add_argument("config")
    a = ap.parse_args()
    if a.cmd == "split":
        split(a.gendir, a.bodies, a.config, a.outdir)
    elif a.cmd == "prune":
        prune(a.srcdir, a.config)
    else:
        gen(a.srcdir, a.gendir, a.image)


if __name__ == "__main__":
    main()
