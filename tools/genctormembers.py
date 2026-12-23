"""Generate constructors that run member constructors in offset order (`T()` calls at this+K, an optional base
`B(name, k)` with its own vtable store, empty value-base vptr members at the d_09a31390 pool word, constant or argument
stores, and an optional final `reg(arg, this)` call): genctormembers.py <out.cc> <address file or comma list>; the asm is
walked symbolically and every event must come in increasing offset order; keeps functions that match."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
        "-fno-rerun-cse-after-loop -fno-optimize-sibling-calls */\n")
EMPTY = "09a31390"


def load(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    pool = {}
    for m in re.finditer(r"\.u?a?long (\S+)\t! ([0-9a-f]{8})", t):
        pool[int(m.group(2), 16)] = m.group(1)
    return ins, pool


def parse(a):
    ins, pool = load(a)
    if len(ins) < 8 or len(ins) > 200:
        return None
    seq = []
    i = 0
    while i < len(ins):
        l = ins[i]
        if l.startswith("jsr @") and i + 1 < len(ins):
            seq += [ins[i + 1], l]
            i += 2
            continue
        if l == "rts":
            break
        if re.match(r"(bsr|bra|bt|bf|jmp|braf|bsrf)", l):
            return None
        seq.append(l)
        i += 1
    reg = {"4": ("this", 0), "5": ("arg", 1), "6": ("arg", 2), "7": ("arg", 3)}
    frame = {}
    ev = []
    for l in seq:
        if l == "nop" or l.startswith("lds.l") or l.startswith("sts.l") or l.startswith("mov.l @r15+"):
            continue
        if re.match(r"mov\.l r\d+,@-r15$", l) or l == "mov r14,r15" or re.match(r"add #-?\d+,r1[45]$", l):
            continue
        if l == "mov r15,r14":
            reg["14"] = ("fp", 0)
            continue
        m = re.match(r"mov\.l r(\d+),@(?:\((\d+),r14\)|r14)$", l)
        if m and reg.get("14") == ("fp", 0):
            frame[int(m.group(2) or 0)] = reg.get(m.group(1))
            continue
        m = re.match(r"mov\.l @(?:\((\d+),r14\)|r14),r(\d+)$", l)
        if m and reg.get("14") == ("fp", 0):
            reg[m.group(2)] = frame.get(int(m.group(1) or 0))
            continue
        m = re.match(r"mov r(\d+),r(\d+)$", l)
        if m:
            reg[m.group(2)] = reg.get(m.group(1))
            continue
        m = re.match(r"mov #(-?\d+),r(\d+)$", l)
        if m:
            reg[m.group(2)] = ("c", int(m.group(1)))
            continue
        m = re.match(r"add #(-?\d+),r(\d+)$", l)
        if m:
            v = reg.get(m.group(2))
            if v is None or v[0] not in ("this", "c"):
                return None
            reg[m.group(2)] = (v[0], v[1] + int(m.group(1)))
            continue
        m = re.match(r"add r(\d+),r(\d+)$", l)
        if m:
            x, y = reg.get(m.group(1)), reg.get(m.group(2))
            if x is None or y is None:
                return None
            if x[0] == "this" and y[0] == "c":
                reg[m.group(2)] = ("this", x[1] + y[1])
            elif x[0] == "c" and y[0] == "this":
                reg[m.group(2)] = ("this", x[1] + y[1])
            else:
                return None
            continue
        m = re.match(r"mov\.w 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", l)
        if m:
            v = int(m.group(2), 16)
            reg[m.group(1)] = ("c", v - 0x10000 if v & 0x8000 else v)
            continue
        m = re.match(r"mov\.l 0x([0-9a-f]+),r(\d+) ! ([0-9a-f]+)$", l)
        if m:
            name = pool.get(int(m.group(1), 16))
            if name is None:
                return None
            reg[m.group(2)] = ("p", m.group(3).zfill(8), name)
            continue
        m = re.match(r"mov\.([bwl]) r(\d+),@(?:\((\d+),r(\d+)\)|\(r0,r(\d+)\)|r(\d+))$", l)
        if m:
            w, src = m.group(1), reg.get(m.group(2))
            if m.group(5):
                base, r0 = reg.get(m.group(5)), reg.get("0")
                if r0 is None or r0[0] != "c":
                    return None
                d = r0[1]
            else:
                d, base = int(m.group(3) or 0), reg.get(m.group(4) or m.group(6))
            if base is None or base[0] != "this" or src is None:
                return None
            off = base[1] + d
            if src[0] == "c":
                ev.append((off, "store", w, ("c", src[1])))
            elif src[0] == "arg":
                ev.append((off, "store", w, ("arg", src[1])))
            elif src[0] == "p" and src[1] == EMPTY and w == "l":
                ev.append((off, "value", None, None))
            elif src[0] == "p" and w == "l" and off == 0 and ev and ev[0][1] == "base":
                ev.append((0, "vptr", None, int(src[1], 16) - 8))
            else:
                return None
            continue
        m = re.match(r"jsr @r(\d+)$", l)
        if m:
            f = reg.get(m.group(1))
            if f is None or f[0] != "p" or not f[2].startswith("FUN_"):
                return None
            r4, r5, r6 = reg.get("4"), reg.get("5"), reg.get("6")
            if r4 and r4[0] == "this" and r4[1] == 0 and not ev and r5 and r5[0] == "p" and r6 and r6[0] == "c":
                ev.append((0, "base", f[1], (r5[2], r6[1])))
            elif r4 and r4[0] == "this":
                ev.append((r4[1], "member", f[1], None))
            elif r4 and r4[0] == "arg" and r5 == ("this", 0):
                ev.append((10 ** 9, "reg", f[1], (r4[1], m.group(1) == "0")))
            else:
                return None
            for r in ("0", "1", "2", "3", "4", "5", "6", "7"):
                reg.pop(r, None)
            continue
        return None
    if not ev:
        return None
    last = -1
    for off, kind, _, _ in ev:
        if kind == "vptr":
            continue
        if off < last:
            return None
        last = off
    return ev


def build(its):
    syms = ["_ZTV10CValueBase=0x09a31388"]
    body = "struct CValueBase {\n    CValueBase() {}\n    virtual ~CValueBase();\n};\n\n"
    for a, ev in its:
        nargs = max([v[0] for o, k, f, v in ev if k == "reg"] + [v[1] for o, k, f, v in ev if k == "store" and v[0] == "arg"] + [0])
        params = ", ".join("int a%d" % i for i in range(1, nargs + 1))
        ptypes = "".join("i" for _ in range(nargs)) or "v"
        syms.append("_ZN%dS%sC1E%s=0x%s" % (len(a) + 1, a, ptypes, a))
        mem = [e for e in ev if e[1] in ("member", "value", "store")]
        base = next((e for e in ev if e[1] == "base"), None)
        vptr = next((e for e in ev if e[1] == "vptr"), None)
        regc = next((e for e in ev if e[1] == "reg"), None)
        pre = ""
        s = ""
        init = []
        pos = 0
        if base:
            pre += 'extern const char name%s[] __asm__("%s");\n' % (a, base[3][0])
            pre += "struct B%s {\n    B%s(const char *n, int k);\n    virtual ~B%s();\n};\n" % (a, a, a)
            syms.append("_ZN%dB%sC2EPKci=0x%s" % (len(a) + 1, a, base[2]))
            init.append("B%s(name%s, %d)" % (a, a, base[3][1]))
            pos = 4
            if not vptr:
                return None
            syms.append("_ZTV%dS%s=0x%08x" % (len(a) + 1, a, vptr[3]))
        tsize = {}
        for i, (off, kind, f, v) in enumerate(mem):
            if kind == "member":
                nxt = mem[i + 1][0] if i + 1 < len(mem) else off + 4
                tsize[f] = min(tsize.get(f, 1 << 30), max(nxt - off, 1))
        for f in sorted(tsize):
            t = "T%s_%s" % (a, f)
            pre += "struct %s {\n    %s();\n    char m_[%d];\n};\n" % (t, t, tsize[f])
            syms.append("_ZN%d%sC1Ev=0x%s" % (len(t), t, f))
        for i, (off, kind, f, v) in enumerate(mem):
            if off < pos:
                return None
            if off > pos:
                s += "    char m_pad%d[%d];\n" % (pos, off - pos)
            if kind == "member":
                t = "T%s_%s" % (a, f)
                s += "    %s m_%d;\n" % (t, off)
                pos = off + tsize[f]
            elif kind == "value":
                s += "    CValueBase m_%d;\n" % off
                pos = off + 4
            else:
                w = f
                ty = "char" if w == "b" else "short" if w == "w" else "int"
                s += "    %s m_%d;\n" % (ty, off)
                init.append("m_%d(%s)" % (off, v[1] if v[0] == "c" else "a%d" % v[1]))
                pos = off + (1 if w == "b" else 2 if w == "w" else 4)
        cb = ""
        if regc:
            pre += 'void ctl%s(int, void *) __asm__("FUN_%s");\n' % (a, regc[2]) if not regc[3][1] else \
                   'int ctl%s(int, void *) __asm__("FUN_%s");\n' % (a, regc[2])
            cb = "    ctl%s(a%d, this);\n" % (a, regc[3][0])
        head = "struct S%s%s {\n    S%s(%s);\n" % (a, " : B%s" % a if base else "", a, params)
        if base:
            head += "    virtual ~S%s();\n" % a
        body += pre + head + s + "};\n\nS%s::S%s(%s)%s\n{\n%s}\n\n" % (a, a, params, (" : " + ", ".join(init)) if init else "", cb)
    return HEAD + "/* asmtree-syms: %s */\n\n" % " ".join(syms) + body


items = []
for a in addrs:
    try:
        ev = parse(a)
    except OSError:
        continue
    if ev and any(e[1] in ("member", "base") for e in ev) and build([(a, ev)]):
        items.append((a, ev))
print("parsed", len(items))
good = []
for a, ev in items:
    open(out, "w").write(build([(a, ev)]))
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        r = clscheck.check(out, None, True)
    print(a, "OK" if r else "FAIL")
    if r:
        good.append((a, ev))
open(out, "w").write(build(good) if good else build(items))
print("matched", len(good), "of", len(items))
