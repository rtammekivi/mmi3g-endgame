#!/usr/bin/env python3
import argparse
import bisect
import os
import re
import struct
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CROSS = "sh4-unknown-linux-gnu-"
GCC = os.path.join(os.environ["GCC_3_3_5"], "gcc")
GCCS = {"3.3": GCC, "2.95": os.path.join(os.environ["GCC_2_95_3"], "gcc"), "3.4": os.path.join(os.environ["GCC_3_4_4"], "gcc"),
        "q3.3": os.path.join(os.environ["GCC_3_3_QNX"], "gcc")}


def compiler(flags):
    gcc = GCC
    rest = []
    for f in flags:
        if f.startswith("-gcc="):
            gcc = GCCS[f[5:]]
        else:
            rest.append(f)
    return gcc, rest
CFLAGS = ["-m4", "-ml", "-O2", "-fno-delayed-branch", "-fno-leading-underscore"]
SLOT_CAP = 0x1000


def run(*cmd, **kw):
    return subprocess.run(cmd, check=True, **kw)


def segments(d):
    ph, phnum = struct.unpack_from("<I", d, 0x1C)[0], struct.unpack_from("<H", d, 0x2C)[0]
    segs = []
    for i in range(phnum):
        t, off, va, _, fs, ms, flags, _ = struct.unpack_from("<8I", d, ph + 32 * i)
        if t == 1:
            segs.append((off, va, fs, bool(flags & 1)))
    return segs


def disassemble(blob, base):
    with tempfile.NamedTemporaryFile(suffix=".bin") as f:
        f.write(blob)
        f.flush()
        out = run(CROSS + "objdump", "-D", "-b", "binary", "-m", "sh4", "-EL", "--adjust-vma=%#x" % base, f.name,
                  capture_output=True, text=True).stdout
    dis = {}
    for line in out.splitlines():
        m = re.match(r"\s*([0-9a-f]+):\s+[0-9a-f]{2} [0-9a-f]{2}\s+(.*)", line)
        if m:
            dis[int(m.group(1), 16)] = m.group(2).replace("\t", " ").strip()
    return dis


def sym(name, used):
    s = re.sub(r"[^A-Za-z0-9_]", "_", name)
    if s[0].isdigit():
        s = "_" + s
    if s in used:
        return None
    used.add(s)
    return s


def quote(b):
    out = []
    for c in b:
        if c == 0x22 or c == 0x5C:
            out.append("\\" + chr(c))
        elif 0x20 <= c < 0x7F:
            out.append(chr(c))
        else:
            out.append("\\%03o" % c)
    return '"' + "".join(out) + '"'


def unquote(q):
    out, i, q = bytearray(), 0, q[1:-1]
    while i < len(q):
        if q[i] == "\\" and q[i + 1] in "01234567":
            out.append(int(q[i + 1:i + 4], 8))
            i += 4
        elif q[i] == "\\":
            out.append(ord(q[i + 1]))
            i += 2
        else:
            out.append(ord(q[i]))
            i += 1
    return bytes(out)


def split_text(b, width=72):
    pieces, cur = [], bytearray()
    for c in b:
        cur.append(c)
        if (c == 0x2C and len(cur) >= 24) or len(cur) >= width:
            pieces.append(bytes(cur))
            cur = bytearray()
    if cur:
        pieces.append(bytes(cur))
    return pieces


def strings(blob, start, end, base):
    i = start
    while i < end:
        j = blob.find(b"\0", i, end)
        if j < 0:
            return
        run_ = blob[i:j]
        if len(run_) >= 4 and all(0x20 <= c < 0x7F or c in (9, 10, 13) for c in run_):
            yield base + i, base + j + 1
            i = j + 1
        else:
            i += 1


def emit_region(out, blob, base, a, b, kind, names, dis, used, labelled):
    if kind == "code":
        i = a
        while i < b:
            if i in names:
                out.write("\t.global %s\n\t.type %s,@function\n%s:\n" % (names[i], names[i], names[i]))
            w = struct.unpack_from("<H", blob, i - base)[0]
            out.write("\t.short 0x%04x\t! %08x %s\n" % (w, i, dis.get(i, "")))
            i += 2
    elif kind == "str":
        n = sym("s_%08x" % a, used)
        out.write("\t.global %s\n%s:\n\t.ascii %s\n\t.byte 0\n" % (n, n, quote(blob[a - base:b - base - 1])))
    else:
        n = sym("d_%08x" % a, used) if labelled else None
        if n:
            out.write("\t.global %s\n%s:\n" % (n, n))
        chunk = blob[a - base:b - base]
        for k in range(0, len(chunk), 16):
            out.write("\t.byte %s\n" % ",".join("0x%02x" % c for c in chunk[k:k + 16]))


def emit_incbin(out, binary, off, base, a, b, kind, names, used, labelled, entries):
    cuts = entries[bisect.bisect_left(entries, a):bisect.bisect_left(entries, b)] if kind == "code" else []
    pos = a
    if kind == "str":
        n = sym("s_%08x" % a, used)
        out.write("\t.global %s\n%s:\n" % (n, n))
    elif kind == "data" and labelled:
        n = sym("d_%08x" % a, used)
        if n:
            out.write("\t.global %s\n%s:\n" % (n, n))
    for e in cuts + [b]:
        if e > pos:
            out.write('\t.incbin "%s", 0x%x, 0x%x\n' % (binary, off + pos - base, e - pos))
            pos = e
        if e < b:
            out.write("\t.global %s\n\t.type %s,@function\n%s:\n" % (names[e], names[e], names[e]))


def load_bodies(bodies):
    funcs, ranges = [], []
    cur = None
    for line in open(bodies):
        p = line.split()
        if p[0] == "F":
            cur = (int(p[1], 16), p[2])
            funcs.append(cur)
        else:
            ranges.append((int(p[1], 16), int(p[2], 16), cur))
    ranges.sort()
    return funcs, ranges


def split_regions(blob, base, fs, va, ranges):
    regions = []
    pos = base
    for a, b, f in ranges:
        if va is None or a < base or b > base + fs or a < pos:
            continue
        if a > pos:
            regions.append((pos, a, "data"))
        regions.append((a, b, "code"))
        pos = b
    if pos < base + fs:
        regions.append((pos, base + fs, "data"))
    split = []
    for a, b, kind in regions:
        if kind == "code":
            split.append((a, b, kind))
            continue
        p = a
        for s_, e in strings(blob, a - base, b - base, base):
            if s_ > p:
                split.append((p, s_, "data"))
            split.append((s_, e, "str"))
            p = e
        if p < b:
            split.append((p, b, "data"))
    return split


def gen(binary, bodies, outdir, incbin=False):
    binary = os.path.abspath(binary)
    d = open(binary, "rb").read()
    segs = segments(d)
    funcs, ranges = load_bodies(bodies)
    os.makedirs(outdir, exist_ok=True)
    used = set()
    names = {}
    for entry, name in sorted(funcs):
        names[entry] = sym(name, used) or sym("%s_%08x" % (name, entry), used)
    firsts, own_end = {}, {}
    for a, b, f in ranges:
        firsts.setdefault(f, a)
        own_end[f] = max(own_end.get(f, 0), b)
    func_starts = sorted(set(firsts.values()))
    entries = sorted(names)

    layout = open(os.path.join(outdir, "layout.txt"), "w")
    layout.write("binary %s %s\n" % (binary, "incbin" if incbin else "asm"))
    tail_off = max(off + fs for off, va, fs, x in segs)
    parts = [(off, va, fs, x, "seg%d" % i) for i, (off, va, fs, x) in enumerate(segs)]
    if tail_off < len(d):
        parts.append((tail_off, None, len(d) - tail_off, False, "tail"))
    for off, va, fs, x, label in parts:
        base = va if va is not None else 0
        blob = d[off:off + fs]
        layout.write("part %s %x %x %x\n" % (label, off, base, fs))
        split = split_regions(blob, base, fs, va, ranges)
        dis = disassemble(blob, base) if x and not incbin else {}
        with open(os.path.join(outdir, label + ".S"), "w") as out:
            out.write("! generated from %s, do not edit\n" % os.path.basename(binary))
            for a, b, kind in split:
                out.write('\n\t.section .r%08x,"%s"\n' % (a, "ax" if x else "aw"))
                layout.write("region %s %x %x %s\n" % (label, a, b, kind))
                if incbin:
                    emit_incbin(out, binary, off, base, a, b, kind, names, used, va is not None, entries)
                else:
                    emit_region(out, blob, base, a, b, kind, names, dis, used, va is not None)
        if va is None:
            continue
        for f in funcs:
            entry, name = f
            if base <= entry < base + fs and f in firsts:
                first = firsts[f]
                k = bisect.bisect_right(func_starts, first)
                nxt = func_starts[k] if k < len(func_starts) else base + fs
                end = nxt if nxt - own_end[f] <= SLOT_CAP else own_end[f]
                layout.write("slot %s %x %x %s\n" % (label, first, min(end, base + fs), names[entry]))
    layout.close()


def load_layout(gendir):
    parts, regions, slots = [], {}, {}
    for line in open(os.path.join(gendir, "layout.txt")):
        p = line.split()
        if p[0] == "binary":
            continue
        if p[0] == "part":
            parts.append((p[1], int(p[2], 16), int(p[3], 16), int(p[4], 16)))
            regions[p[1]] = []
        elif p[0] == "region":
            regions[p[1]].append((int(p[2], 16), int(p[3], 16), p[4]))
        else:
            slots[p[4]] = (p[1], int(p[2], 16), int(p[3], 16))
    for label, rs in regions.items():
        for a, b, kind in rs:
            if kind == "str":
                slots["s_%08x" % a] = (label, a, b)
            elif kind == "data" and label != "tail":
                slots.setdefault("d_%08x" % a, (label, a, b))
    return parts, regions, slots


def build(gendir, output, overrides, workdir):
    parts, regions, slots = load_layout(gendir)
    os.makedirs(workdir, exist_ok=True)
    objs = []
    for label, off, base, size in parts:
        o = os.path.join(workdir, label + ".o")
        run(CROSS + "as", "-little", "--no-pad-sections", "-o", o, os.path.join(gendir, label + ".S"))
        objs.append(o)
    replaced = {}
    defsyms = []
    for src in overrides:
        stem = os.path.splitext(os.path.basename(src))[0]
        o = os.path.join(workdir, "ovr_%s.o" % stem)
        compiled = src.endswith((".c", ".cc"))
        if compiled:
            s = os.path.join(workdir, "ovr_%s.s" % stem)
            extra = []
            for line in open(src):
                m = re.match(r"\s*/[/*]\s*asmtree-cflags:\s*(.*?)\s*(\*/)?\s*$", line)
                if m:
                    extra += m.group(1).split()
                m = re.match(r"\s*/[/*]\s*asmtree-syms:\s*(.*?)\s*(\*/)?\s*$", line)
                if m:
                    defsyms += ["--defsym=" + sym for sym in m.group(1).split()]
            gcc, extra = compiler(extra)
            run(os.path.join(gcc, "xgcc"), "-B" + gcc + "/", *CFLAGS, *extra, "-S", "-o", s, src)
            run(CROSS + "as", "-little", "-o", o, s)
        else:
            run(CROSS + "as", "-little", "-o", o, src)
        defined = [l.split()[-1] for l in run(CROSS + "nm", "--defined-only", "-g", o, capture_output=True,
                                               text=True).stdout.splitlines()]
        targets = [n for n in defined if n in slots]
        if len(targets) != 1:
            sys.exit("%s: must define exactly one replaced symbol, defines %s" % (src, defined))
        label, a, b = slots[targets[0]]
        sec = ".ovr%08x" % a
        syms = run(CROSS + "objdump", "-t", o, capture_output=True, text=True).stdout
        m = re.search(r"^([0-9a-f]{8}) g\s.*\s%s$" % re.escape(targets[0]), syms, re.M)
        if not m or int(m.group(1), 16) != 0:
            sys.exit("%s: %s must come first in the file so it keeps its address" % (src, targets[0]))
        secs = run(CROSS + "objdump", "-h", o, capture_output=True, text=True).stdout
        for name in (".text", ".rodata", ".data"):
            if re.search(r"\s%s\s" % re.escape(name), secs) and name != ".text":
                m = re.search(r"\s%s\s+([0-9a-f]+)" % re.escape(name), secs)
                if int(m.group(1), 16):
                    if compiled and name != ".text":
                        sys.exit("%s: uses %s; only code may change in a function override" % (src, name))
        size = sum(int(m.group(1), 16) for m in re.finditer(r"^\s*\d+\s+\.(?:text|rodata|data)\S*\s+([0-9a-f]+)", secs, re.M))
        if size > b - a:
            sys.exit("%s: %s needs %d bytes, its slot %x-%x has %d" % (src, targets[0], size, a, b, b - a))
        run(CROSS + "objcopy", "--rename-section", ".text=%s" % sec, "--rename-section", ".rodata=%s" % sec,
            "--rename-section", ".data=%s" % sec, o)
        replaced[a] = (b, sec, targets[0])
        objs.append(o)

    weaken = ["--weaken-symbol=%s" % name for b, sec, name in replaced.values()]
    if weaken:
        for label, off, base, size in parts:
            run(CROSS + "objcopy", *weaken, os.path.join(workdir, label + ".o"))

    script = ["SECTIONS", "{"]
    for label, off, base, size in parts:
        fill = "0x00090009" if label == "seg0" else "0x00000000"
        script.append("  .%s 0x%x : {" % (label, base))
        skip_to = None
        for a, b, kind in regions[label]:
            if skip_to is not None and a < skip_to:
                continue
            skip_to = None
            script.append("    . = 0x%x;" % (a - base))
            if a in replaced:
                end, sec, name = replaced[a]
                script.append("    KEEP(*(%s))" % sec)
                script.append('    ASSERT(. <= 0x%x, "%s does not fit its slot");' % (end - base, name))
                script.append("    . = 0x%x;" % (end - base))
                skip_to = end
            else:
                script.append("    KEEP(*%s.o(.r%08x))" % (label, a))
        script.append("    . = 0x%x;" % size)
        script.append("  } = %s" % fill)
    script.append("  /DISCARD/ : { *(*) }")
    script.append("}")
    lds = os.path.join(workdir, "link.ld")
    open(lds, "w").write("\n".join(script) + "\n")
    elf = os.path.join(workdir, "out.elf")
    run(CROSS + "ld", "-EL", "--no-check-sections", "-T", lds, *defsyms, "-o", elf, *objs)

    image = bytearray()
    for label, off, base, size in parts:
        b = os.path.join(workdir, label + ".bin")
        run(CROSS + "objcopy", "-O", "binary", "-j", "." + label, elf, b)
        data = open(b, "rb").read()
        if len(data) != size:
            sys.exit("%s: built %d bytes, expected %d" % (label, len(data), size))
        if len(image) < off <= len(image) + 0x1000:
            image += bytes(off - len(image))
        if len(image) != off:
            sys.exit("%s: file offset mismatch" % label)
        image += data
    open(output, "wb").write(image)
    os.chmod(output, 0o755)


def words(blob, addr, names):
    out = []
    i = 0
    while i < len(blob):
        if (addr + i) % 4 == 0 and i + 4 <= len(blob):
            v = struct.unpack_from("<I", blob, i)[0]
            out.append("\t.long %s\t! %08x\n" % (names.get(v, "0x%08x" % v), addr + i))
            i += 4
        else:
            out.append("\t.byte 0x%02x\t! %08x\n" % (blob[i], addr + i))
            i += 1
    return out


def source_lines(gendir, label, a, b, regions, slots):
    head = open(os.path.join(gendir, "layout.txt")).readline().split()
    if head[0] != "binary" or head[2] != "incbin":
        yield from open(os.path.join(gendir, label + ".S"))
        return
    import io
    d = open(head[1], "rb").read()
    parts = [l.split() for l in open(os.path.join(gendir, "layout.txt")) if l.startswith("part ")]
    off, base, size = next((int(p[2], 16), int(p[3], 16), int(p[4], 16)) for p in parts if p[1] == label)
    blob = d[off:off + size]
    names = {sa: n for n, (lb, sa, sb) in slots.items() if lb == label and not n.startswith(("s_", "d_"))}
    rs = [r for r in regions[label] if a <= r[0] < b]
    dis = disassemble(blob[rs[0][0] - base:rs[-1][1] - base], rs[0][0]) if rs else {}
    out = io.StringIO()
    used = set()
    for ra, rb, kind in rs:
        out.write('\t.section .r%08x,"ax"\n' % ra)
        emit_region(out, blob, base, ra, rb, kind, names, dis, used, True)
    yield from out.getvalue().splitlines(True)


def extract(gendir, name):
    parts, regions, slots = load_layout(gendir)
    if name not in slots:
        sys.exit("%s: not a function or string of the tree" % name)
    label, a, b = slots[name]
    kinds = {r[0]: r[2] for r in regions[label]}
    names = {}
    for n, (lb, sa, sb) in slots.items():
        if not n.startswith("d_"):
            names.setdefault(sa, n)
    keep, code = False, False
    body = []
    pending, cur, cur_start = b"", None, 0
    for line in source_lines(gendir, label, a, b, regions, slots):
        m = re.match(r"\t\.section \.r([0-9a-f]{8}),", line)
        if m:
            if pending:
                body += words(pending, cur_start, names)
                pending = b""
            addr = int(m.group(1), 16)
            keep = a <= addr < b
            cur, cur_start = addr, addr
            code = code or (keep and kinds.get(addr) == "code")
            continue
        if not keep or not line.strip():
            continue
        g = re.match(r"\t\.(global|type) (\w+)", line)
        if g and g.group(2) != name:
            continue
        if line.startswith("\t.byte ") and kinds.get(cur) == "data":
            pending += bytes(int(x, 16) for x in line[6:].strip().split(","))
            continue
        if pending:
            body += words(pending, cur_start, names)
            pending = b""
        if line.startswith("\t.ascii "):
            body += ["\t.ascii %s\n" % quote(piece) for piece in split_text(unquote(line[8:].strip()))]
            continue
        body.append(line)
    if pending:
        body += words(pending, cur_start, names)
    sys.stdout.write("! %s %x-%x, extracted from the generated tree\n" % (name, a, b))
    sys.stdout.write("\t.section %s\n" % (".text" if code else ".rodata"))
    sys.stdout.writelines(body)


def main():
    ap = argparse.ArgumentParser(description="Generated assembly tree for a firmware binary, with C overrides")
    sub = ap.add_subparsers(dest="cmd", required=True)
    g = sub.add_parser("gen")
    g.add_argument("binary")
    g.add_argument("bodies")
    g.add_argument("gendir")
    g.add_argument("--incbin", action="store_true", help="untouched regions as .incbin slices (large binaries)")
    b = sub.add_parser("build")
    b.add_argument("gendir")
    b.add_argument("output")
    b.add_argument("overrides", nargs="*")
    b.add_argument("--work", default=None)
    e = sub.add_parser("extract")
    e.add_argument("gendir")
    e.add_argument("name")
    a = ap.parse_args()
    if a.cmd == "gen":
        gen(a.binary, a.bodies, a.gendir, a.incbin)
    elif a.cmd == "extract":
        extract(a.gendir, a.name)
    else:
        build(a.gendir, a.output, a.overrides, a.work or a.output + ".work")


if __name__ == "__main__":
    main()
