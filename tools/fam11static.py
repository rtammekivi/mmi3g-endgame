"""Generate static initializers whose items call registration helpers (trace infos, 0807c028/0807b720 pairs, 0807b794/0807c174/08079644 finalizers) with literal arguments: genstaticmixed.py <out.cc> <address list>; the g recompute points come from the movt r8 sites, the arguments from the literal loads before each call; keeps functions that match."""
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
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
"""
INIT = {"8609af8", "80795a8", "807c028", "807b720", "8078040", "8084d7e", "8084e20", "807c900"}
FINI = {"8609ae0", "8079644", "807b794", "807c174", "8077774", "8084da2", "8084e30", "807c94c"}
KNOWN = INIT | FINI


def hexv(tok):
    if tok.startswith("0x"):
        return int(tok[2:], 16)
    return int(tok[-8:], 16)


def name(tok):
    if tok.startswith("0x"):
        return "d_0" + tok[3:] if len(tok) == 10 else "d_" + tok[2:].zfill(8)
    return tok


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    pool = {}
    for m in re.finditer(r"\.(?:u)?a?long (\S+)", t):
        tok = m.group(1)
        pool[hexv(tok)] = name(tok)
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    first = re.search(r"\.short 0x[0-9a-f]{4}\t! ([0-9a-f]{8}) (.*)", t)
    lab = a if first.group(2).startswith("mov.l r8,@-r15") and not os.environ.get("LABSHIFT") else "%08x" % (int(a, 16) - 4)
    calls = []
    marks = []
    tg = []
    gr = None
    regs = {}
    skip = -1
    for i, l in enumerate(ins):
        if i == skip:
            continue
        m = re.match(r"mov\.l 0x[0-9a-f]+,r(\d) ! ([0-9a-f]+)$", l)
        if m:
            regs[int(m.group(1))] = ("L", int(m.group(2), 16))
            continue
        m = re.match(r"mov #(-?\d+),r([4-7])$", l)
        if m:
            regs[int(m.group(2))] = ("I", int(m.group(1)))
            continue
        if re.match(r"tst (r\d+),\1$", l) and l not in ("tst r0,r0", "tst r1,r1") and gr in (None, l) and i + 1 < len(ins):
            gr = l
            m = re.match(r"bt(?:\.s)? 0x([0-9a-f]+)$", ins[i + 1])
            if m:
                tg.append(int(m.group(1), 16))
            elif re.match(r"bf(?:\.s)? 0x", ins[i + 1]) and i + 2 < len(ins):
                m = re.match(r"bra 0x([0-9a-f]+)$", ins[i + 2])
                if m:
                    tg.append(int(m.group(1), 16))
        if l in ("jsr @r1", "jmp @r1"):
            fn = regs.get(1)
            if not fn or fn[0] != "L" or ("%x" % fn[1]) not in KNOWN:
                return None
            args = []
            for r in range(4, 8):
                if r in regs:
                    args.append(regs[r])
            if i + 1 < len(ins):
                m = re.match(r"mov #(-?\d+),r([4-7])$", ins[i + 1])
                if m:
                    args = [x for x in args]
                    regs2 = dict(regs)
                    regs2[int(m.group(2))] = ("I", int(m.group(1)))
                    args = [regs2[r] for r in range(4, 8) if r in regs2]
                    skip = i + 1
            calls.append(("%x" % fn[1], args))
            regs = {k: v for k, v in regs.items() if k > 7}
    if os.environ.get("DBG"):
        print(a, len(tg), len(calls))
    if len(tg) != len(calls):
        return None
    for i in range(len(tg)):
        if i == 0 or abs(tg[i] - tg[i - 1]) > 4:
            marks.append(i)
    return lab, calls, sorted(set(marks)), pool


def argsfor(fn, args):
    n = {"8609af8": 2, "8609ae0": 1, "80795a8": 2, "807c028": 4, "807b720": 4, "807b794": 1, "807c174": 1, "8079644": 1, "8078040": 2, "8077774": 1, "8084d7e": 2, "8084da2": 1, "8084e20": 2, "8084e30": 1, "807c900": 3, "807c94c": 1}[fn]
    if len(args) != n:
        return None
    return args


items = []
for a in addrs:
    try:
        r = parse(a)
    except OSError:
        continue
    if not r:
        continue
    lab, calls, marks, pool = r
    s = ""
    decl = []
    ok = True
    body = ""
    vars_ = {}
    for ci, (fn, args) in enumerate(calls):
        if argsfor(fn, args) is None:
            ok = False
            break
        if ci in marks or ci == 0:
            body += "    g = priority == k && initialize == %s;\n" % ("1" if fn in INIT else "0")
        al = []
        for kind, v in args:
            if kind == "I":
                al.append(str(v))
            else:
                if v not in pool:
                    ok = False
                    break
                if v not in vars_:
                    vars_[v] = "x%s_%d" % (a, len(vars_))
                    decl.append('extern char %s[] __asm__("%s");\n' % (vars_[v], pool[v]))
                al.append(vars_[v])
        if not ok:
            break
        body += "    if (int c = g)\n        cb0%s(%s);\n" % (fn, ", ".join(al))
    if not ok:
        continue
    sig = {"8609af8": "const void *, const void *", "8609ae0": "const void *", "80795a8": "const void *, const void *", "807c028": "const void *, const void *, const void *, const void *",
           "807b720": "const void *, const void *, const void *, int", "807b794": "const void *",
           "807c174": "const void *", "8079644": "const void *", "8078040": "const void *, const void *", "8077774": "const void *", "8084d7e": "const void *, const void *", "8084da2": "const void *", "8084e20": "const void *, const void *", "8084e30": "const void *", "807c900": "const void *, const void *, const void *", "807c94c": "const void *"}
    used = []
    for fn, _ in calls:
        if fn not in used:
            used.append(fn)
    protos = "".join('void cb0%s(%s) __asm__("FUN_0%s");\n' % (fn, sig[fn], fn) for fn in used)
    text = "".join(decl) + protos
    text += 'void staticInit%s(int initialize, int priority) __asm__("FUN_%s");\n\n' % (a, lab)
    text += "void staticInit%s(int initialize, int priority)\n{\n    int k = 0xffff;\n    int g;\n%s}\n\n" % (a, body)
    items.append((a, lab, text))
open(out, "w").write(HEAD + "".join(b for _, _, b in items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(out, None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
good = [x for x in items if x[1] not in bad]
open(out + ".all", "w").write(HEAD + "".join(b for _, _, b in items))
open(out, "w").write(HEAD + "".join(b for _, _, b in good))
print("matched", len(good), "of", len(items), "bad", sorted(bad)[:20])
