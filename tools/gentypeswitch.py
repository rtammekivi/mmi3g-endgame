#!/usr/bin/env python3
"""Generate the engineering/request message handlers `trace; switch (msg->type) { case 11: ..; case 12: ..; case 1: ..;
default: warning ..}` (cases tested 11, >11 -> 12, 1; arms in that order) from the asm and keep those that match.
Run in nix develop: gentypeswitch.py <out.cc>. Env GEN_RANGES limits addresses."""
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
REGMAP = {}
METH = {"FUN_08079ddc": "info", "FUN_08079d18": "warning", "FUN_08079c54": "error"}


def parse(path):
    t = open(path).read()
    if "@function" not in t:
        return None
    ins = [m.group(1).strip() for m in re.finditer(r"\.short 0x[0-9a-f]+\t! [0-9a-f]{8} (.*)", t)]
    pool = {}
    for m in re.finditer(r"\.(?:u)?a?long (\S+)\t! ([0-9a-f]{8})", t):
        pool[int(m.group(2), 16)] = m.group(1)
    addrs = [int(m.group(1), 16) for m in re.finditer(r"\.short 0x[0-9a-f]+\t! ([0-9a-f]{8}) ", t)]
    return ins, pool


def psym(p):
    if p is None:
        return None
    if p.startswith(("FUN_", "d_", "s_")):
        return p
    m = re.match(r"0x0?([0-9a-f]{7})$", p)
    if m:
        v = int(m.group(1), 16)
        return ("d_%08x" if v >= 0x093caf60 else "FUN_%08x") % v
    return None


def block(stmts_ins, pool, regs0):
    regs = dict(regs0)
    out = []
    n = len(stmts_ins)
    i = 0
    while i < n:
        s = stmts_ins[i]
        m = re.match(r"mov\.l 0x([0-9a-f]+),(r\d+) !", s)
        if m:
            regs[m.group(2)] = ("pool", psym(pool.get(int(m.group(1), 16))))
        elif re.match(r"mov (r\d+),(r\d+)$", s):
            a, b = re.match(r"mov (r\d+),(r\d+)$", s).groups()
            regs[b] = ("reg", a)
        elif re.match(r"mov #(-?\d+),(r\d+)$", s):
            v, r = re.match(r"mov #(-?\d+),(r\d+)$", s).groups()
            regs[r] = ("imm", int(v))
        elif re.match(r"jsr @(r\d+)$", s):
            fn = regs.get(re.match(r"jsr @(r\d+)$", s).group(1))
            if not fn or fn[0] != "pool" or not fn[1] or not fn[1].startswith("FUN_"):
                return None
            if i + 1 < n:
                d = stmts_ins[i + 1]
                m2 = re.match(r"mov (r\d+),(r\d+)$", d)
                m3 = re.match(r"mov #(-?\d+),(r\d+)$", d)
                if m2:
                    regs[m2.group(2)] = ("reg", m2.group(1))
                elif m3:
                    regs[m3.group(2)] = ("imm", int(m3.group(1)))
                elif d != "nop":
                    return None
            out.append((fn[1], {r: regs.get(r) for r in ("r4", "r5", "r6", "r7")}))
            for r in ("r1", "r4", "r5", "r6", "r7", "r0"):
                regs.pop(r, None)
            i += 1
        elif s in ("nop",) or s.startswith("bra") or s.startswith("mov.l @("):
            pass
        else:
            return None
        i += 1
    return out


def build(a, ins, pool):
    try:
        i0 = next(k for k, s in enumerate(ins) if s == "cmp/eq #11,r0")
    except StopIteration:
        return None
    bras = [k for k, s in enumerate(ins) if s.startswith("bra") and k > i0]
    if len(bras) < 5:
        return None
    tree_end = bras[1] + 2
    arms_ins = []
    cur = []
    k = tree_end
    for _ in range(3):
        cur = []
        while not ins[k].startswith("bra"):
            cur.append(ins[k])
            k += 1
        k += 2
        arms_ins.append(cur)
    default = ins[k:]
    j = None
    for idx, s in enumerate(default):
        m = re.match(r"mov\.l 0x([0-9a-f]+),r1 !", s)
        if m and pool.get(int(m.group(1), 16)) == "FUN_0807970c":
            j = idx
    if j is None:
        return None
    default = default[:j + 2]
    selfr = msgr = None
    for s_ in ins[:8]:
        m_ = re.match(r"mov r4,(r\d+)$", s_)
        if m_:
            selfr = m_.group(1)
        m_ = re.match(r"mov r5,(r\d+)$", s_)
        if m_:
            msgr = m_.group(1)
    if not selfr or not msgr:
        return None
    regs0 = {selfr: ("self",), msgr: ("msg",), "r14": ("trace",), "r0": ("type",)}
    REGMAP.clear()
    REGMAP.update({selfr: "self", msgr: "m", "r14": "TRACE", "r0": "m->type"})
    blocks = [block(b, pool, regs0) for b in arms_ins] + [block(default[:-2], pool, regs0)]
    if any(b is None for b in blocks):
        return None
    return blocks


def argexpr(v, names):
    if v is None:
        return None
    kind = v[0]
    if kind == "reg":
        return REGMAP.get(v[1])
    if kind == "imm":
        return str(v[1])
    if kind == "pool":
        return names.setdefault(v[1], "x%d" % len(names))
    return None


def emit(a, ins, pool, blocks):
    names = {}
    protos = {}
    body = []
    labels = {}
    typeoff = None
    for s in ins:
        m = re.match(r"mov\.l @\((\d+),r\d+\),r0", s)
        if m:
            typeoff = int(m.group(1))
            break
    if typeoff is None:
        return None
    infom = next((pool.get(int(re.match(r"mov\.l 0x([0-9a-f]+),r5 !", s).group(1), 16)) for s in ins[:14] if re.match(r"mov\.l 0x([0-9a-f]+),r5 !", s)), None)
    infosym = psym(infom)
    if not infosym:
        return None
    for case, b in zip(("11", "12", "1", None), blocks):
        body.append("    case %s:" % case if case else "    default:")
        for fn, regs in b:
            if fn in METH:
                st = psym(regs["r5"][1]) if regs["r5"] and regs["r5"][0] == "pool" else None
                if st is None:
                    return None
                nm = names.setdefault(st, "x%d" % len(names))
                extra = ""
                if fn == "FUN_08079d18":
                    extra = ", m->type"
                body.append("        trace.%s(%s%s);" % (METH[fn], nm, extra))
            else:
                args = []
                kinds = []
                for r in ("r4", "r5", "r6", "r7"):
                    if regs[r] is None:
                        break
                    e = argexpr(regs[r], names)
                    if e is None or e == "TRACE":
                        return None
                    args.append(e)
                    kinds.append("char *" if e == "self" else ("MSG *" if e == "m" else "int"))
                key = fn
                if protos.setdefault(key, kinds) != kinds:
                    return None
                body.append("        c%s(%s);" % (fn[4:], ", ".join(args)))
        body.append("        break;")
    L = ["struct MSG%s { char pad[%d]; int type; };" % (a, typeoff)]
    L.append('extern const CHBTraceInfo info%s __asm__("%s");' % (a, infosym))
    for s, nm in names.items():
        L.append('extern const char %s_%s[] __asm__("%s");' % (nm, a, s))
    for fn, kinds in protos.items():
        L.append('void c%s(%s) __asm__("%s");' % (fn[4:], ", ".join(k.replace("MSG", "MSG" + a) for k in kinds), fn))
    L.append('void h%s(char *self, MSG%s *m) __asm__("FUN_%s");' % (a, a, a))
    L.append("void h%s(char *self, MSG%s *m)" % (a, a))
    L.append("{")
    L.append("    CHBTrace trace(&info%s);" % a)
    L.append("    switch (m->type) {")
    L += body
    L.append("    }")
    L.append("}")
    txt = "\n".join(L) + "\n"
    txt = re.sub(r"\b(x\d+)\b(?!_)", lambda mm: mm.group(1) + "_" + a, txt)
    return txt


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
        if "cmp/eq #11,r0" not in ins:
            continue
        b = build(a, ins, pool)
        if not b:
            continue
        t = emit(a, ins, pool, b)
        if t:
            srcs[a] = t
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
