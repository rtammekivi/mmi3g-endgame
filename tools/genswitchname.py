"""Generate hb/switchNameAll.cc: functions that map an int (or *p) through a jump-table switch to string constants (default string loaded before the range check). The cases come from the firmware table bytes; keeps only functions that match. Run in nix develop: genswitchname.py <out.cc> [addresses file]"""
import glob, os, re, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck
from classdb import fw, off

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
only = set(open(sys.argv[2]).read().split()) if len(sys.argv) > 2 else None
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */\n\n"


STRS = None


def sym(v):
    global STRS
    if STRS is None:
        import pickle
        STRS = pickle.load(open("out/asmindex.pkl", "rb"))[0]
    h = "%08x" % v
    return ("s_" if h in STRS else "d_") + h


def word(a):
    return int.from_bytes(bytes(fw[off(a):off(a) + 4]), "little")


def lit(t, w):
    return ((t + 4) & ~3) + (w & 0xff) * 4


def parse(path, a):
    t = open(path).read()
    ins = []
    for l in t.split("\n"):
        if l.startswith("\t.short"):
            m = re.search(r"! ([0-9a-f]{8}) (.*)$", l)
            ins.append((int(m.group(1), 16), re.sub(r"\s+", " ", m.group(2).split(" !")[0]).strip()))
    texts = [i[1] for i in ins]
    if "braf r1" not in texts:
        return None
    bi = texts.index("braf r1")
    head = texts[:bi]
    m = [re.fullmatch(r"cmp/hi r1,(r[45])", x) for x in head]
    m = [x for x in m if x]
    if len(m) != 1:
        return None
    reg = m[0].group(1)
    deref = ("mov.l @%s,%s" % (reg, reg)) in head
    unsigned = "extu.b r1,r1" in head
    bias = 0
    for x in head:
        mm = re.fullmatch(r"add #(-?\d+),%s" % reg, x)
        if mm:
            bias = int(mm.group(1))
    mm = [re.fullmatch(r"mov #(\d+),r1", x) for x in head]
    mm = [x for x in mm if x]
    if len(mm) != 1:
        return None
    n = int(mm.group(1) if False else mm[0].group(1)) + 1
    mv = [i for i in ins[:bi] if i[1].startswith("mova ")]
    if len(mv) != 1:
        return None
    tab = int(mv[0][1].split()[1].split(",")[0], 16)
    entries = [fw[off(tab) + i] for i in range(n)]
    if not unsigned:
        entries = [e - 256 if e > 127 else e for e in entries]
    base = ins[bi][0] + 4
    dflt = None
    for x_addr, x in ins[:bi]:
        mm = re.fullmatch(r"mov\.l 0x([0-9a-f]+),r0", x)
        if mm:
            dflt = sym(word(int(mm.group(1), 16)))
    if dflt is None:
        return None
    arms = {}
    cases = []
    for i, e in enumerate(entries):
        tgt = base + e
        if tgt not in arms:
            w = int.from_bytes(bytes(fw[off(tgt):off(tgt) + 2]), "little")
            if w >> 8 != 0xd0:
                return None
            arms[tgt] = sym(word(lit(tgt, w)))
        cases.append((i - bias, tgt))
    return dict(reg=reg, deref=deref, dflt=dflt, arms=arms, cases=cases, order=sorted(arms))


def emit(a, p):
    syms = {}
    for v in list(p["arms"].values()) + [p["dflt"]]:
        syms[v] = "str_" + v[2:]
    L = ["extern const char %s[] __asm__(\"%s\");" % (syms[v], v) for v in sorted(syms)]
    if p["deref"]:
        sig = "const char *name%s(%sconst int *p)" % (a, "int, " if p["reg"] == "r5" else "")
        sw = "*p"
    else:
        sig = "const char *name%s(%sint v)" % (a, "int, " if p["reg"] == "r5" else "")
        sw = "v"
    L.append("")
    L.append("%s __asm__(\"FUN_%s\");" % (sig, a))
    L.append("")
    L.append(sig)
    L.append("{")
    L.append("    switch (%s) {" % sw)
    for t in p["order"]:
        cs = sorted(c for c, tt in p["cases"] if tt == t)
        for c in cs:
            L.append("    case %d:" % c)
        L.append("        return %s;" % syms[p["arms"][t]])
    L.append("    default:")
    L.append("        return %s;" % syms[p["dflt"]])
    L.append("    }")
    L.append("}")
    return "\n".join(L) + "\n"


items = []
for f in sorted(glob.glob(d + "FUN_*.S")):
    a = os.path.basename(f)[4:12]
    if only is not None and a not in only:
        continue
    t = open(f).read()
    if "braf r1" not in t or t.count(".section") != 3 and False:
        continue
    try:
        p = parse(f, a)
    except Exception:
        p = None
    if p:
        items.append((a, emit(a, p)))
print(len(items), "candidates")
good = []
bad = []
for a, t in items:
    open("out/sn_try.cc", "w").write(HEAD + t)
    if clscheck.check("out/sn_try.cc", None, False):
        good.append(t)
        print("ok", a)
    else:
        bad.append(a)
open(sys.argv[1], "w").write(HEAD + "\n".join(good))
print(len(good), "of", len(items))
print("bad", " ".join(bad))
