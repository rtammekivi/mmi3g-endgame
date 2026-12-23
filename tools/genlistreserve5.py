"""Generate hb/hbListReserveInst.cc from the asm tree (out/build-hnav/MMI3GApplication/asm/seg0): every CHBList reserve instance whose element type (size, operator=, constructor/destructor addresses) is read from the asm; keeps only functions that match. Run from the repo root inside nix develop: tools/genlistreserve.py <out.cc>"""
import glob, re, os, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else None
GEN_SKIP = set(open(os.environ["GEN_SKIP"]).read().split()) if os.environ.get("GEN_SKIP") else set()
FLAGS = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
EXCL = set(sys.argv[2].split()) if len(sys.argv) > 2 else set()
feat = {}
for f in sorted(glob.glob(d + "FUN_*.S")):
    t = open(f).read()
    if "FUN_0807e760" not in t or "FUN_0807e79c" not in t or "mov.l @(4,r4),r1" not in t:
        continue
    addr = os.path.basename(f)[4:12]
    if (GEN_ONLY is not None and addr not in GEN_ONLY) or addr in GEN_SKIP:
        continue
    if addr in EXCL:
        continue
    pool = re.findall(r"\.(?:u)?a?long (FUN_[0-9a-f]+)", t)
    if "FUN_0807e79c" in pool:
        pool = pool[:pool.index("FUN_0807e79c") + 1]
    if pool[:1] != ["FUN_0807e760"] or pool[-1:] != ["FUN_0807e79c"]:
        continue
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    size = None
    for i, l in enumerate(ins):
        m = re.match(r"mov #(-?\d+),r(?:0|1)$", l)
        if m and i + 1 < len(ins):
            nxt = " ".join(ins[i + 1:i + 4])
            if "shld r" in nxt:
                size = 1 << int(m.group(1)); break
            if "mul.l r1," in nxt:
                size = int(m.group(1)); break
        m = re.match(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)$", l)
        if m and i + 1 < len(ins) and "mul.l r1," in " ".join(ins[i + 1:i + 3]):
            size = int(m.group(1), 16); break
    if size is None and "shll2 r4" in ins and "shll r4" not in ins and "shll8 r4" not in ins and "shll16 r4" not in ins:
        size = 4
    if size is None:
        continue
    off = None
    if len(pool) == 5:
        for i, l in enumerate(ins):
            if l.endswith("! " + pool[3][4:].lstrip("0")) and i + 2 < len(ins) and ins[i + 1].startswith("mov") is not None:
                for j in range(i + 1, min(i + 5, len(ins))):
                    m = re.match(r"add #(\d+),r4$", ins[j])
                    if m:
                        off = int(m.group(1))
                        break
                break
    if not off:
        continue
    feat[addr] = dict(size=size, pool=pool, n=len(ins), off=off)


def emit(a, ft, kind):
    E = "R" + a
    p = ft["pool"]
    L = []
    syms = []
    ln = len(E)
    if len(p) == 3:
        copy = p[1]
        L.append("struct %s { char m_d[%d]; };" % (E, ft["size"]))
        if kind == "int4" and ft["size"] == 4:
            L[-1] = "struct %s { int v; };" % E
    elif len(p) == 5:
        ctor, copy, dtor = p[1], p[2], p[3]
        o = ft["off"]
        L.append("struct %sS {\n    ~%sS();\n    char m_d[%d];\n};" % (E, E, ft["size"] - o))
        L.append("struct %s {\n    %s();\n    char m_p[%d];\n    %sS m_s;\n};" % (E, E, o, E))
        syms.append("_ZN%d%sC1Ev=0x%s" % (ln, E, ctor[4:]))
        syms.append("_ZN%d%sSD1Ev=0x%s" % (ln + 1, E, dtor[4:]))
    else:
        return None, None
    syms.append("_Z10hbListCopyI%d%sEvPT_PKS1_i=0x%s" % (ln, E, copy[4:]))
    syms.append("_ZN7CHBListI%d%sE7reserveEi=0x%s" % (ln, E, a))
    L.append("template void CHBList<%s>::reserve(int n);" % E)
    return "\n".join(L), syms


def build(items, path):
    allsyms = []
    for a, t, s in items:
        allsyms += s
    body = FLAGS + "/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c %s */\n#include \"CHBList.h\"\n\n" % " ".join(allsyms)
    body += "\n\n".join(t for _, t, _ in items) + "\n"
    open(path, "w").write(body)


items = []
for a, ft in feat.items():
    t, s = emit(a, ft, "x")
    if t:
        items.append((a, t, s))
build(items, "out/rv_try.cc")
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/rv_try.cc", None, True)
out = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
print(len(items), "tried", len(items) - len(bad), "ok", out[:300] if "error" in out else "")
good = [x for x in items if x[0] not in bad]
build(good, sys.argv[1])
open("out/rv_bad.txt", "w").write(" ".join(sorted(bad)))
