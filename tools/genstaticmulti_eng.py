#!/usr/bin/env python3
"""Generate multi-call static initializers (guards `priority == 0xffff && initialize == 1/0`, recomputed where the
firmware recomputes it) from the asm and keep those that match. Run in nix develop:
genstaticmulti.py <out.cc> [address-file]. Env GEN_RANGES=lo-hi,... limits addresses."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ""))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
        "-fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n")


def parse(path):
    t = open(path).read()
    if "@function" not in t:
        return None
    ins = []
    for m in re.finditer(r"\.short 0x[0-9a-f]+\t! ([0-9a-f]{8}) (.*)", t):
        ins.append((int(m.group(1), 16), m.group(2).strip()))
    pool = {}
    for m in re.finditer(r"\.(?:u)?a?long (\S+)\t! ([0-9a-f]{8})", t):
        pool[int(m.group(2), 16)] = m.group(1)
    return ins, pool


def sym(p):
    if p.startswith(("FUN_", "d_", "s_")):
        return p
    m = re.match(r"0x0?([0-9a-f]{7})$", p)
    if m:
        v = int(m.group(1), 16)
        return ("d_%08x" if v >= 0x093caf60 else "FUN_%08x") % v
    return None


def setreg(regs, s, pool):
    m = re.match(r"mov\.l 0x([0-9a-f]+),(r\d+) !", s)
    if m:
        pv = pool.get(int(m.group(1), 16))
        if pv and re.match(r"0x[0-9a-f]+$", pv) and int(pv, 16) < 0x08040000:
            regs[m.group(2)] = ("imm", int(pv, 16))
            return True
        v = sym(pv) if pv else None
        if v is None:
            return False
        regs[m.group(2)] = ("pool", v)
        return True
    m = re.match(r"mov #(-?\d+),(r\d+)$", s)
    if m:
        regs[m.group(2)] = ("imm", int(m.group(1)))
        return True
    return False


def build(ins, pool):
    regs = {}
    calls = []
    seg = []
    i = 0
    n = len(ins)
    while i < n:
        s = ins[i][1]
        if setreg(regs, s, pool):
            seg.append(s)
        elif re.match(r"(jsr|jmp) @(r\d+)$", s):
            fn = regs.get(s.split()[1][1:])
            if fn is None or fn[0] != "pool" or not fn[1].startswith("FUN_"):
                return None
            if i + 1 < n:
                setreg(regs, ins[i + 1][1], pool)
            args = []
            for r in ("r4", "r5", "r6", "r7"):
                if r not in regs:
                    break
                args.append(regs[r])
            rec = None
            if any(x.startswith("movt") for x in seg):
                rec = 1 if any(x.startswith("cmp/eq #1") for x in seg) else 0
            calls.append((fn[1], args, rec))
            seg = []
            regs = {}
            i += 1
        else:
            seg.append(s)
        i += 1
    return calls


def emit(a, ins, calls):
    lab = "%08x" % (int(a, 16) - (0 if ins[1][1] == "mov r4,r0" else 4))
    names = {}
    protos = {}
    for fn, args, rec in calls:
        kinds = tuple(x[0] for x in args)
        if protos.setdefault(fn, kinds) != kinds:
            return None
        for ar in args:
            if ar[0] == "pool" and ar[1] not in names:
                names[ar[1]] = "x%s_%d" % (a, len(names))
    L = []
    for s, nm in names.items():
        L.append('extern char %s[] __asm__("%s");' % (nm, s))
    for fn, kinds in protos.items():
        L.append('void cb%s(%s) __asm__("%s");' % (fn[4:], ", ".join("const void *" if k == "pool" else "int" for k in kinds) or "void", fn))
    L.append('void staticInit%s(int initialize, int priority) __asm__("FUN_%s");' % (a, lab))
    L.append("")
    L.append("void staticInit%s(int initialize, int priority)" % a)
    L.append("{")
    L.append("    int k = 0xffff;")
    pol = 1
    for idx, (fn, args, rec) in enumerate(calls):
        if idx == 0:
            L.append("    int g = priority == k && initialize == 1;")
        elif rec is not None:
            pol = rec
            L.append("    g = priority == k && initialize == %d;" % pol)
        L.append("    if (int c = g)")
        L.append("        cb%s(%s);" % (fn[4:], ", ".join(names[x[1]] if x[0] == "pool" else str(x[1]) for x in args)))
    L.append("}")
    return "\n".join(L) + "\n\n", lab


def main():
    out = sys.argv[1]
    rng = [tuple(int(x, 16) for x in r.split("-")) for r in os.environ.get("GEN_RANGES", "0-ffffffff").split(",")]
    addrs = open(sys.argv[2]).read().split() if len(sys.argv) > 2 else None
    srcs = {}
    for f in sorted(os.listdir(D)):
        m = re.match(r"FUN_([0-9a-f]{8})\.S$", f)
        if not m:
            continue
        a = m.group(1)
        v = int(a, 16)
        if addrs is not None and a not in addrs:
            continue
        if not any(lo <= v < hi for lo, hi in rng):
            continue
        p = parse(D + f)
        if not p:
            continue
        ins, pool = p
        txt = "\n".join(s for _, s in ins)
        if "cmp/eq #1,r0" not in txt or "! ffff" not in txt or len(ins) < 20:
            continue
        calls = build(ins, pool)
        if not calls:
            continue
        e = emit(a, ins, calls)
        if e:
            srcs[a] = e
    print(len(srcs), "candidates")
    good = dict(srcs)
    for rnd in range(3):
        open("out/to_try.cc", "w").write(HEAD + "".join(good[a][0] for a in sorted(good)))
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            clscheck.check("out/to_try.cc", None, True)
        t = buf.getvalue()
        if "error" in t:
            print(t[:3000])
            sys.exit(1)
        bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", t))
        badn = [a for a in good if good[a][1] in bad]
        if not badn:
            break
        for a in badn:
            del good[a]
    open(out, "w").write(HEAD + "".join(good[a][0] for a in sorted(good)))
    print("kept", len(good), "of", len(srcs))
    print(" ".join(sorted(good)))
    print("failed", " ".join(sorted(set(srcs) - set(good))))


if __name__ == "__main__":
    main()
