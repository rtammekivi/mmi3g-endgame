#!/usr/bin/env python3
"""Generate `trace; one log call with a constant string; constant stores into self (or self + K)` functions from
the asm and keep those that match. Run in nix develop: genfieldreset.py <out.cc>. Env GEN_RANGES limits addresses."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ""))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
        "-fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
        "/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */\n"
        "#include \"CHBTrace.h\"\n\n")
METH = {"FUN_08079ddc": "info", "FUN_08079d18": "warning", "FUN_08079c54": "error"}


def parse(path):
    t = open(path).read()
    if "@function" not in t:
        return None
    ins = [m.group(1).strip() for m in re.finditer(r"\.short 0x[0-9a-f]+\t! [0-9a-f]{8} (.*)", t)]
    pool = {}
    for m in re.finditer(r"\.(?:u)?a?long (\S+)\t! ([0-9a-f]{8})", t):
        pool[int(m.group(2), 16)] = m.group(1)
    return ins, pool


def poolsym(pool, s, reg):
    m = re.match(r"mov\.l 0x([0-9a-f]+),%s !" % reg, s)
    if not m:
        return None
    p = pool.get(int(m.group(1), 16))
    if p is None:
        return None
    if p.startswith(("FUN_", "d_", "s_")):
        return p
    mm = re.match(r"0x0?([0-9a-f]{7})$", p)
    if mm:
        v = int(mm.group(1), 16)
        return ("d_%08x" if v >= 0x093caf60 else "FUN_%08x") % v
    return None


def build(a, ins, pool):
    selfr = None
    base = 0
    for s in ins[:6]:
        m = re.match(r"mov r4,(r\d+)$", s)
        if m:
            selfr = m.group(1)
        m = re.match(r"add #(\d+),(r\d+)$", s)
        if m and selfr and m.group(2) == selfr:
            base = int(m.group(1))
    if not selfr:
        return None
    call = None
    info = None
    strs = None
    stores = []
    regs = {}
    for k, s in enumerate(ins):
        m = re.match(r"mov #(-?\d+),(r\d+)$", s)
        if m and m.group(2) not in ("r6", "r7"):
            regs[m.group(2)] = int(m.group(1))
        m = re.match(r"mov\.l (r\d+),@\((\d+),%s\)$" % selfr, s)
        if m and m.group(1) in regs:
            stores.append((int(m.group(2)), regs[m.group(1)]))
        m = re.match(r"mov\.l (r\d+),@%s$" % selfr, s)
        if m and m.group(1) in regs:
            stores.append((0, regs[m.group(1)]))
        t = poolsym(pool, s, "r5")
        if t and t.startswith("d_") and info is None:
            info = t
        elif t and t.startswith("s_") and strs is None:
            strs = t
        t = poolsym(pool, s, "r1")
        if t and t in METH and call is None:
            call = METH[t]
    if not (info and strs and call and stores):
        return None
    if sum(1 for s in ins if s.startswith("jsr")) != 3:
        return None
    return info, strs, call, stores, base


def emit(a, info, strs, call, stores, base):
    L = ['extern const CHBTraceInfo i%s __asm__("%s");' % (a, info), 'extern const char s%s[] __asm__("%s");' % (a, strs)]
    L.append('void f%s(char *self) __asm__("FUN_%s");' % (a, a))
    L.append("void f%s(char *self)" % a)
    L.append("{")
    if base:
        L.append("    char *b = self + %d;" % base)
    L.append("    CHBTrace trace(&i%s);" % a)
    L.append("    trace.%s(s%s);" % (call, a))
    for off, v in stores:
        L.append("    *(int *)(%s + %d) = %d;" % ("b" if base else "self", off, v))
    L.append("}")
    return "\n".join(L) + "\n"


def main():
    out = sys.argv[1]
    rng = [tuple(int(x, 16) for x in r.split("-")) for r in os.environ.get("GEN_RANGES", "0-ffffffff").split(",")]
    srcs = {}
    for f in sorted(os.listdir(D)):
        m = re.match(r"FUN_([0-9a-f]{8})\.S$", f)
        if not m:
            continue
        a = m.group(1)
        v = int(a, 16)
        if not any(lo <= v < hi for lo, hi in rng):
            continue
        p = parse(D + f)
        if not p:
            continue
        ins, pool = p
        if not any("8079758" in str(x) for x in pool.values()) and "FUN_08079758" not in pool.values():
            continue
        r = build(a, ins, pool)
        if r:
            srcs[a] = emit(a, *r)
    print(len(srcs), "candidates")
    good = dict(srcs)
    for rnd in range(3):
        open("out/to_try.cc", "w").write(HEAD + "\n".join(good[a] for a in sorted(good)))
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            clscheck.check("out/to_try.cc", None, True)
        t = buf.getvalue()
        if "error" in t:
            print(t[:3000])
            sys.exit(1)
        bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", t))
        badn = [a for a in good if a in bad]
        if not badn:
            break
        for a in badn:
            del good[a]
    open(out, "w").write(HEAD + "\n".join(good[a] for a in sorted(good)))
    print("kept", len(good), "of", len(srcs))
    print(" ".join(sorted(good)))
    print("failed", " ".join(sorted(set(srcs) - set(good))))


if __name__ == "__main__":
    main()
