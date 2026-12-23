"""Generate hb/hbListResizeInst.cc from the asm tree (out/build-hnav/MMI3GApplication/asm/seg0): every CHBList resize instance whose element type (size, operator=, constructor/destructor addresses) is read from the asm; keeps only functions that match. Run from the repo root inside nix develop: tools/genlistresize.py <out.cc>"""
import glob, re, os, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else None
GEN_SKIP = set(open(os.environ["GEN_SKIP"]).read().split()) if os.environ.get("GEN_SKIP") else set()
FLAGS = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
feat = {}
for f in sorted(glob.glob(d + "FUN_*.S")):
    t = open(f).read()
    if "FUN_080849a4" not in t or "FUN_08084a3c" not in t:
        continue
    addr = os.path.basename(f)[4:12]
    if (GEN_ONLY is not None and addr not in GEN_ONLY) or addr in GEN_SKIP:
        continue
    pool = re.findall(r"\.(?:u)?a?long (FUN_[0-9a-f]+)", t)
    if len(pool) < 3 or pool[0] != "FUN_080849a4" or pool[1] != "FUN_08084a3c":
        continue
    if "mov.w 0x" not in t or "! 330" not in t:
        continue
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    size = None
    for i, l in enumerate(ins):
        m = re.match(r"mov #(-?\d+),r1$", l)
        if m and i + 1 < len(ins):
            nxt = " ".join(ins[i + 1:i + 3])
            if "shld r1," in nxt:
                size = 1 << int(m.group(1)); break
            if "mul.l r1," in nxt:
                size = int(m.group(1)); break
        m = re.match(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)$", l)
        if m and i + 1 < len(ins) and "mul.l r1," in " ".join(ins[i + 1:i + 3]):
            size = int(m.group(1), 16); break
    memn = None
    for l in ins:
        m = re.match(r"mov #(\d+),r6$", l)
        if m:
            memn = int(m.group(1))
    if addr in ('0878b010','087890c8','0878d25c','087b62dc'):
        continue
    feat[addr] = dict(size=size, reserve=pool[2][4:], copy=pool[3] if len(pool) > 3 else None, memn=memn)

VARIANTS = [("op", "op"), ("opv", "opv"), ("mem", "mem"), ("pod3", "pod3"), ("i", "i"), ("ll", "ll"), ("s2", "s2"), ("c", "c"), ("sh", "sh")]


def emit(a, ft, kind):
    E = "E" + a
    L = []
    c = ft["copy"]
    if kind in ("op", "opv"):
        if ft["size"] is None or c in (None, "FUN_08049910", "FUN_0804d180"):
            return None
        if kind == "op":
            L.append("struct %s {\n    %s &operator=(const %s &e) __asm__(\"%s\");\n    char m_d[%d];\n};" % (E, E, E, c, ft["size"]))
        else:
            L.append("struct %s {\n    void operator=(const %s &e) __asm__(\"%s\");\n    char m_d[%d];\n};" % (E, E, c, ft["size"]))
    elif kind == "mem":
        if c != "FUN_08049910" or not ft["memn"]:
            return None
        L.append("struct %s { int m[%d]; };" % (E, ft["memn"] // 4))
    elif kind == "pod3":
        if c != "FUN_0804d180":
            return None
        L.append("struct %s { int m[3]; };" % E)
    else:
        if c in ("FUN_08049910", "FUN_0804d180") or c is None:
            pass
        if not (c is None or c.endswith("084cfc") or c < "FUN_08060000") and False:
            return None
        body = {"i": "int v;", "ll": "long long v;", "s2": "int a, b;", "c": "char v;", "sh": "short v;"}[kind]
        L.append("struct %s { %s };" % (E, body))
    L.append("template <> void CHBList<%s>::reserve(int n);" % E)
    L.append("template void CHBList<%s>::resize(int n, const %s &fill);" % (E, E))
    return "\n".join(L)


def build(items, path):
    syms = " ".join("_ZN7CHBListI%d%sE7reserveEi=0x%s _ZN7CHBListI%d%sE6resizeEiRKS0_=0x%s" % (len(a) + 1, "E" + a, feat[a]["reserve"], len(a) + 1, "E" + a, a) for a, _ in items)
    body = FLAGS + "/* asmtree-syms: memcpy=0x08049910 __movstrSI12_i4=0x0804d180 %s */\n#include \"CHBList.h\"\n\n" % syms
    body += "\n\n".join(t for _, t in items) + "\n"
    open(path, "w").write(body)


remaining = dict(feat)
matched = {}
for name, kind in VARIANTS:
    items = [(a, t) for a, ft in remaining.items() for t in [emit(a, ft, kind)] if t]
    if not items:
        continue
    build(items, "out/rs_try.cc")
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check("out/rs_try.cc", None, True)
    out = buf.getvalue()
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
    if ("error" in out) and not bad:
        print(name, "ERR", out[:400])
        continue
    good = [(a, t) for a, t in items if a not in bad]
    print(name, len(items), len(good))
    for a, t in good:
        matched[a] = (kind, t)
        del remaining[a]
print("matched", len(matched), "remaining", len(remaining))
print(" ".join(sorted(remaining)))
build([(a, matched[a][1]) for a in sorted(matched)], sys.argv[1])
