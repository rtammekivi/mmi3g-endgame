#!/usr/bin/env python3
"""Generate `const char *name(int v, bool flag)` enum-to-string functions (two switches on v selected by flag, a
failure call on the global enum object and a default string) from the asm and keep those that match. The asm is
executed for the probe values to read the case table. Run in nix develop: genenumname.py <out.cc>. Env GEN_ASM, GEN_ONLY
(address list), GEN_CANDS (file whose first column is an address), GEN_RANGES limit the functions."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
        "-fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n\n")
FAIL = "FUN_086fb7b4"


def labels():
    res = []
    for f in sorted(os.listdir(D)):
        if f.startswith("data_"):
            for m in re.finditer(r"\.global ([sd])_([0-9a-f]{8})", open(D + f).read()):
                res.append((int(m.group(2), 16), "%s_%s" % (m.group(1), m.group(2))))
    ext = os.environ.get("GEN_EXTERN", D + "../../extern.txt")
    if os.path.exists(ext):
        for l in open(ext):
            m = re.match(r"([sd])_([0-9a-f]{8})\b", l.strip())
            if m:
                res.append((int(m.group(2), 16), l.split()[0]))
    res = sorted(set(res))
    return res


def symfor(lab, addr):
    import bisect
    i = bisect.bisect_right(lab, (addr, "~")) - 1
    a, n = lab[i]
    return n, addr - a


def s32(x):
    x &= 0xffffffff
    return x - (1 << 32) if x >> 31 else x


WORDS = {}
BYTES = {}


def parse(path):
    t = open(path).read()
    ins = []
    WORDS.clear()
    BYTES.clear()
    pos = None
    for line in t.split("\n"):
        m = re.match(r"\t\.section \.r([0-9a-f]{8})", line)
        if m:
            pos = int(m.group(1), 16)
            continue
        m = re.match(r"\t\.(short|long) 0x([0-9a-f]+)\t! ([0-9a-f]{8})", line)
        if m:
            pos = int(m.group(3), 16)
            n = 2 if m.group(1) == "short" else 4
            for i in range(n):
                BYTES[pos + i] = (int(m.group(2), 16) >> (8 * i)) & 0xff
            pos += n
            continue
        m = re.match(r'\t\.ascii "(.*)"$', line)
        if m and pos is not None:
            import codecs
            for c in codecs.decode(m.group(1), "unicode_escape").encode("latin1"):
                BYTES[pos] = c
                pos += 1
            continue
        m = re.match(r"\t\.byte ([0-9a-fx,]+)(?:\t! ([0-9a-f]{8}))?$", line)
        if m:
            if m.group(2):
                pos = int(m.group(2), 16)
            for b in m.group(1).split(","):
                BYTES[pos] = int(b, 0)
                pos += 1
    for m in re.finditer(r"\.short 0x[0-9a-f]+\t! ([0-9a-f]{8}) (.*)", t):
        ins.append((int(m.group(1), 16), m.group(2).strip()))
    return ins


def run(ins, v, flag):
    pc = {a: k for k, (a, _) in enumerate(ins)}
    regs = {"r%d" % i: 0 for i in range(16)}
    regs["r5"], regs["r6"] = v, flag
    T = 0
    k = 0
    fail = None
    steps = 0

    def val(x):
        return regs[x]

    def step(s):
        nonlocal T, fail
        m = re.match(r"tst (r\d+),(r\d+)$", s)
        if m:
            T = int((val(m.group(1)) & val(m.group(2)) & 0xffffffff) == 0)
            return
        m = re.match(r"mov (r\d+),(r\d+)$", s)
        if m:
            regs[m.group(2)] = val(m.group(1))
            return
        m = re.match(r"mov #(-?\d+),(r\d+)$", s)
        if m:
            regs[m.group(2)] = int(m.group(1))
            return
        m = re.match(r"mov\.[lw] 0x[0-9a-f]+,(r\d+) ! ([0-9a-f]+)$", s)
        if m:
            x = int(m.group(2), 16)
            regs[m.group(1)] = s32(x) if len(m.group(2)) == 8 else x
            return
        m = re.match(r"cmp/(eq|gt|ge|hi|hs) (r\d+),(r\d+)$", s)
        if m:
            a, b = s32(val(m.group(3))), s32(val(m.group(2)))
            ua, ub = a & 0xffffffff, b & 0xffffffff
            T = int({"eq": a == b, "gt": a > b, "ge": a >= b, "hi": ua > ub, "hs": ua >= ub}[m.group(1)])
            return
        m = re.match(r"cmp/eq #(-?\d+),r0$", s)
        if m:
            T = int(s32(regs["r0"]) == int(m.group(1)))
            return
        m = re.match(r"cmp/(pl|pz) (r\d+)$", s)
        if m:
            T = int(s32(val(m.group(2))) > 0 if m.group(1) == "pl" else s32(val(m.group(2))) >= 0)
            return
        m = re.match(r"add #(-?\d+),(r\d+)$", s)
        if m:
            regs[m.group(2)] = s32(val(m.group(2)) + int(m.group(1)))
            return
        m = re.match(r"mova 0x([0-9a-f]+),r0$", s)
        if m:
            regs["r0"] = int(m.group(1), 16)
            return
        m = re.match(r"mov\.([bw]) @\(r0,(r\d+)\),(r\d+)$", s)
        if m:
            ad = (regs["r0"] + val(m.group(2))) & 0xffffffff
            if m.group(1) == "b":
                x = BYTES[ad]
                x = x - 256 if x >> 7 else x
            else:
                x = BYTES[ad] | (BYTES[ad + 1] << 8)
                x = x - 65536 if x >> 15 else x
            regs[m.group(3)] = x
            return
        m = re.match(r"extu\.([bw]) (r\d+),(r\d+)$", s)
        if m:
            regs[m.group(3)] = val(m.group(2)) & (0xff if m.group(1) == "b" else 0xffff)
            return
        m = re.match(r"(add|sub) (r\d+),(r\d+)$", s)
        if m:
            d = val(m.group(2)) if m.group(1) == "add" else -val(m.group(2))
            regs[m.group(3)] = s32(val(m.group(3)) + d)
            return
        if s.startswith(("mov.l r14,@-r15", "sts.l pr", "nop", "lds.l", "mov.l @r15+")):
            return
        if s.startswith("mov r14,r15"):
            return
        raise ValueError(s)

    while True:
        steps += 1
        if steps > 200 or k >= len(ins):
            raise ValueError("loop")
        a, s = ins[k]
        if re.match(r"(bt|bf)(\.s)? ", s):
            tgt = int(s.split()[1], 16)
            taken = T if s.startswith("bt") else 1 - T
            if s.split()[0].endswith(".s"):
                step(ins[k + 1][1])
            if taken:
                k = pc[tgt]
            else:
                k += 1 + (1 if s.split()[0].endswith(".s") else 0)
            continue
        if s.startswith("bra "):
            tgt = int(s.split()[1], 16)
            step(ins[k + 1][1])
            k = pc[tgt]
            continue
        if s.startswith("braf "):
            tgt = a + 4 + val(s.split()[1])
            step(ins[k + 1][1])
            k = pc[tgt]
            continue
        if s.startswith("jsr @r1"):
            if regs["r1"] != 0x86fb7b4:
                raise ValueError("call")
            fail = (regs["r4"], regs["r5"] if False else None)
            step(ins[k + 1][1])
            fail = (regs["r4"], regs["r5"])
            k += 2
            continue
        if s.startswith("rts"):
            return regs["r0"], fail
        step(s)
        k += 1


def probes(ins):
    ps = {0, 1, 2, -1}
    for a, s in ins:
        m = re.match(r"mov\.[lw] 0x[0-9a-f]+,r\d+ ! ([0-9a-f]+)$", s)
        if m:
            x = int(m.group(1), 16)
            x = s32(x) if len(m.group(1)) == 8 else x
            if 0x08000000 <= x < 0x0a000000:
                continue
            ps |= set(range(x - 24, x + 28))
        m = re.match(r"(?:cmp/eq|mov) #(-?\d+),r\d+$", s)
        if m:
            x = int(m.group(1))
            ps |= {x, x - 1, x + 1}
    small = [x for x in ps if abs(x) < 6000]
    if small:
        ps |= set(range(min(small) - 2, max(small) + 3))
    return sorted(ps)


def build(a, lab):
    ins = parse(D + "FUN_%s.S" % a)
    if not ins or not ins[1][1].startswith("tst r6,r6"):
        return None
    cases = {0: {}, 1: {}}
    dflt = None
    line = None
    obj = None
    try:
        for flag in (0, 1):
            for v in probes(ins):
                r0, fail = run(ins, v, flag)
                if fail:
                    dflt = r0
                    obj, line = fail
                else:
                    cases[flag][v] = r0
    except (ValueError, KeyError):
        return None
    if dflt is None or not cases[0] or not cases[1]:
        return None
    for r in list(dflt if isinstance(dflt, list) else [dflt]) + [x for c in cases.values() for x in c.values()] + [obj]:
        if not 0x09000000 <= (r & 0xffffffff) < 0x0a000000 or symfor(lab, r & 0xffffffff)[1] > 8:
            return None
    return cases, dflt, obj & 0xffffffff, line


def emit(a, spec, lab):
    cases, dflt, obj, line = spec
    syms = {}

    def sym(addr):
        n, off = symfor(lab, addr & 0xffffffff)
        syms.setdefault(n, "p%s" % n[2:])
        return "(%s + %d)" % (syms[n], off) if off else syms[n]

    on, ooff = symfor(lab, obj)
    body = []
    body.append("    if (flag) {\n        switch (v) {")
    for v, r in sorted(cases[1].items()):
        body.append("        case %d: return %s;" % (v, sym(r)))
    body.append("        }\n    } else {\n        switch (v) {")
    for v, r in sorted(cases[0].items(), key=lambda kv: kv[0] & 0xffffffff):
        body.append("        case %d: return %s;" % (v, sym(r)))
    body.append("        }\n    }")
    body.append("    enumFail(o%s%s, %d);" % (on[2:], "" if not ooff else " + %d" % ooff, line))
    body.append("    return %s;" % sym(dflt))
    decl = ['extern char o%s[] __asm__("%s");' % (on[2:], on)]
    for n, p in sorted(syms.items()):
        decl.append('extern const char %s[] __asm__("%s");' % (p, n))
    return decl, "const char *CN%s::name(int v, bool flag)\n{\n%s\n}\n" % (a, "\n".join(body)), on


def main():
    out = sys.argv[1]
    rng = [tuple(int(x, 16) for x in r.split("-")) for r in os.environ.get("GEN_RANGES", "0-ffffffff").split(",")]
    only = set(os.environ.get("GEN_ONLY", "").split())
    if os.environ.get("GEN_CANDS"):
        only |= {l.split()[0] for l in open(os.environ["GEN_CANDS"])}
    lab = labels()
    srcs = {}
    for f in sorted(os.listdir(D)):
        m = re.match(r"FUN_([0-9a-f]{8})\.S$", f)
        if not m:
            continue
        a = m.group(1)
        v = int(a, 16)
        if (only and a not in only) or not any(lo <= v < hi for lo, hi in rng):
            continue
        t = open(D + f).read()
        if "FUN_086fb7b4" not in t:
            continue
        spec = build(a, lab)
        if spec:
            srcs[a] = emit(a, spec, lab)
    print(len(srcs), "candidates")
    good = dict(srcs)
    for rnd in range(3):
        text = HEAD + 'void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");\n'
        decls = sorted({d for a in good for d in good[a][0]})
        text += "\n".join(decls) + "\n\n"
        for a in sorted(good):
            text += 'class CN%s {\npublic:\n    const char *name(int v, bool flag) __asm__("FUN_%s");\n};\n\n' % (a, a)
        text += "\n".join(good[a][1] for a in sorted(good))
        open("out/to_try.cc", "w").write(text)
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            clscheck.check("out/to_try.cc", None, True)
        t = buf.getvalue()
        if "error" in t and "differs" not in t:
            print(t[:3000])
            sys.exit(1)
        bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", t))
        badn = [a for a in good if a in bad]
        if not badn:
            break
        for a in badn:
            del good[a]
    open(out, "w").write(text)
    print("kept", len(good), "of", len(srcs))
    print(" ".join(sorted(good)))
    print("failed", " ".join(sorted(set(srcs) - set(good))))


if __name__ == "__main__":
    main()
