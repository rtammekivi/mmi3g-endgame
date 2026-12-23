"""Generate constructors that only store constants and construct CHBString members from literals (or empty): genctorconst.py <out.cc> <address file>; members come from a symbolic walk over the stores at this+offset (byte/short/int constants, `CHBString(const char *)` calls at this+offset with their literal, the empty-string pool word as a default CHBString), declared in offset order and initialised in that order; keeps functions that match."""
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
        "-fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n")
STRCTOR = "08078040"
EMPTY = "09a31390"


def load(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    pool = {}
    for m in re.finditer(r"\.u?a?long (\S+)\t! ([0-9a-f]{8})", t):
        pool[int(m.group(2), 16)] = m.group(1)
    return ins, pool


def sym(n):
    return n


def parse(a):
    ins, pool = load(a)
    if len(ins) < 10 or len(ins) > 120 or ins[0] != "mov.l r8,@-r15" and ins[0] != "mov.l r14,@-r15":
        return None
    reg = {"4": ("this", 0)}
    fields = {}
    delay = None
    pending = None
    i = 0
    state = list(ins)
    n = len(state)
    saved = []
    idx = 0
    # reorder delay slots: execute jsr after its delay slot
    seq = []
    while idx < n:
        l = state[idx]
        if l.startswith("jsr @") or l.startswith("bsr") or l.startswith("bra") or l.startswith("bt") or l.startswith("bf"):
            if l.startswith("jsr @") and idx + 1 < n:
                seq.append(state[idx + 1])
                seq.append(l)
                idx += 2
                continue
            return None
        seq.append(l)
        idx += 1
    prologue = True
    for l in seq:
        if l in ("rts", "nop") or l.startswith("lds.l") or l.startswith("sts.l") or l.startswith("mov.l @r15+") or l.startswith("mov.l r") and l.endswith(",@-r15"):
            continue
        if l in ("mov r15,r14", "mov r14,r15"):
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
            if v is None or v[0] != "this":
                return None
            reg[m.group(2)] = ("this", v[1] + int(m.group(1)))
            continue
        m = re.match(r"mov\.[lw] 0x([0-9a-f]+),r(\d+) ! ([0-9a-f]+)$", l)
        if m:
            name = pool.get(int(m.group(1), 16))
            if name is None:
                return None
            reg[m.group(2)] = ("p", m.group(3).zfill(8), name)
            continue
        m = re.match(r"mov\.([bwl]) r(\d+),@(?:\((\d+),r(\d+)\)|r(\d+))$", l)
        if m:
            w, src = m.group(1), reg.get(m.group(2))
            d, base = int(m.group(3) or 0), reg.get(m.group(4) or m.group(5))
            if base is None or base[0] != "this" or src is None:
                return None
            off = base[1] + d
            if src[0] == "c":
                fields[off] = (w, "c", src[1])
            elif src[0] == "p" and src[1] == EMPTY and w == "l":
                fields[off] = ("l", "s", None)
            else:
                return None
            continue
        m = re.match(r"jsr @r(\d+)$", l)
        if m:
            f = reg.get(m.group(1))
            if f is None or f[0] != "p" or f[1] != STRCTOR:
                return None
            this, lit = reg.get("4"), reg.get("5")
            if this is None or this[0] != "this" or lit is None or lit[0] != "p":
                return None
            fields[this[1]] = ("l", "s", lit[2])
            continue
        return None
    if not fields:
        return None
    return fields


def build(its):
    syms = []
    body = ""
    for a, f in its:
        syms.append("_ZN%dS%sC2Ev=0x%s" % (len(a) + 1, a, a))
    for a, f in its:
        s = "struct S%s {\n" % a
        init = []
        pos = 0
        for off in sorted(f):
            w, kind, v = f[off]
            size = 1 if w == "b" else 2 if w == "w" else 4
            if off < pos:
                return None
            if off > pos:
                s += "    char m_pad%d[%d];\n" % (pos, off - pos)
            ty = "char" if w == "b" else "short" if w == "w" else "int"
            if kind == "s":
                s += "    CHBString m_%d;\n" % off
                init.append("m_%d(%s)" % (off, "lit%s_%d" % (a, off) if v else ""))
            else:
                s += "    %s m_%d;\n" % (ty, off)
                init.append("m_%d(%d)" % (off, v))
            pos = off + size
        s += "    S%s();\n};\n\n" % a
        lits = "".join('extern const char lit%s_%d[] __asm__("%s");\n' % (a, off, f[off][2]) for off in sorted(f) if f[off][1] == "s" and f[off][2])
        init = [x for x in init if not x.endswith("()")]
        body += lits + s + "S%s::S%s()%s\n{\n}\n\n" % (a, a, (" : " + ", ".join(init)) if init else "")
    return HEAD + "/* asmtree-syms: %s _ZN9CHBStringC1EPKc=0x08078040 */\n#include \"CHBString.h\"\n\n" % " ".join(syms) + body


items = []
for a in addrs:
    try:
        f = parse(a)
    except OSError:
        continue
    if f:
        items.append((a, f))
print("parsed", len(items))
if items:
    src = build(items)
    open(out, "w").write(src)
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check(out, None, True)
    res = buf.getvalue()
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
    if "rror" in res and not bad:
        print(res[:1500])
        sys.exit(1)
    good = [x for x in items if x[0] not in bad]
    open(out, "w").write(build(good) if good else HEAD)
    print("matched", len(good), "of", len(items), "bad", sorted(bad))
