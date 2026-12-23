"""Generate hb/hbListInsertInst.cc from the asm tree (out/build-hnav/MMI3GApplication/asm/seg0): CHBList insert instances of plain element types, keeping only functions that match. Run from the repo root inside nix develop: genlistinsert.py <out.cc>"""
import glob, re, os, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else None
GEN_SKIP = set(open(os.environ["GEN_SKIP"]).read().split()) if os.environ.get("GEN_SKIP") else set()
FLAGS = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
EXCL = set(open("out/ins_done.txt").read().split()) if os.path.exists("out/ins_done.txt") else set()
feat = {}
for f in sorted(glob.glob(d + "FUN_*.S")):
    t = open(f).read()
    if not ("FUN_080848b8" in t and "FUN_0807e760" in t and "FUN_08084a3c" in t):
        continue
    a = os.path.basename(f)[4:12]
    if (GEN_ONLY is not None and a not in GEN_ONLY) or a in GEN_SKIP:
        continue
    if a in EXCL:
        continue
    pool = [p for p in re.findall(r"\.(?:u)?a?long (\S+)", t) if p.startswith("FUN_")]
    if pool[:3] != ["FUN_080848b8", "FUN_08084a3c", "FUN_0807e760"] or pool[-1] != "FUN_0807e79c":
        continue
    mid = [p for p in pool[3:-1]]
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
        if re.match(r"shll2 r", l) and size is None:
            size = 4
    feat[a] = dict(mid=mid, size=size)


def emit(a, ft, kind):
    E = "I" + a
    ln = len(E)
    mid = ft["mid"]
    size = ft["size"]
    if size is None:
        return None
    syms = []
    L = []
    helpers = ("FUN_08049910", "FUN_0804d180")
    if kind == "pod":
        if len(mid) not in (1, 2) or (len(mid) == 2 and mid[1] not in helpers):
            return None
        copy = mid[0]
        L.append("struct %s { int m[%d]; };" % (E, size // 4) if size % 4 == 0 else "struct %s { char m[%d]; };" % (E, size))
    elif kind in ("op", "opv"):
        if len(mid) != 2 or mid[1] in helpers:
            return None
        copy = mid[0]
        r = ("%s &" % E) if kind == "op" else "void "
        L.append("struct %s {\n    %s operator=(const %s &e) __asm__(\"%s\");\n    char m_d[%d];\n};" % (E, r, E, mid[1], size))
    elif kind == "cd":
        if len(mid) != 3:
            return None
        ctor, copy, dtor = mid
        L.append("struct %s {\n    %s();\n    ~%s();\n    char m_d[%d];\n};" % (E, E, E, size))
        syms.append("_ZN%d%sC1Ev=0x%s" % (ln, E, ctor[4:]))
        syms.append("_ZN%d%sD1Ev=0x%s" % (ln, E, dtor[4:]))
    elif kind == "cdo":
        if len(mid) != 4:
            return None
        ctor, copy, dtor, op = mid
        L.append("struct %s {\n    %s();\n    ~%s();\n    %s &operator=(const %s &e) __asm__(\"%s\");\n    char m_d[%d];\n};" % (E, E, E, E, E, op, size))
        syms.append("_ZN%d%sC1Ev=0x%s" % (ln, E, ctor[4:]))
        syms.append("_ZN%d%sD1Ev=0x%s" % (ln, E, dtor[4:]))
    elif kind.startswith("p:"):
        order = kind[2:]
        if len(mid) != len(order):
            return None
        role = dict(zip(order, mid))
        ctor, copy = role.get("c"), role["k"]
        dtor, op = role.get("d"), role.get("o")
        head = "struct %s {\n" % E
        if ctor:
            head += "    %s();\n" % E
        if dtor:
            head += "    ~%s();\n" % E
        if op:
            head += "    %s &operator=(const %s &e) __asm__(\"%s\");\n" % (E, E, op)
        L.append(head + "    char m_d[%d];\n};" % size)
        if ctor:
            syms.append("_ZN%d%sC1Ev=0x%s" % (ln, E, ctor[4:]))
        if dtor:
            syms.append("_ZN%d%sD1Ev=0x%s" % (ln, E, dtor[4:]))
    elif kind == "cod":
        if len(mid) != 4:
            return None
        ctor, copy, op, dtor = mid
        L.append("struct %s {\n    %s();\n    ~%s();\n    %s &operator=(const %s &e) __asm__(\"%s\");\n    char m_d[%d];\n};" % (E, E, E, E, E, op, size))
        syms.append("_ZN%d%sC1Ev=0x%s" % (ln, E, ctor[4:]))
        syms.append("_ZN%d%sD1Ev=0x%s" % (ln, E, dtor[4:]))
    elif kind == "vco":
        if len(mid) != 3:
            return None
        ctor, copy, op = mid
        L.append("struct %s {\n    %s();\n    virtual ~%s();\n    %s &operator=(const %s &e) __asm__(\"%s\");\n    char m_d[%d];\n};" % (E, E, E, E, E, op, size - 4))
        syms.append("_ZN%d%sC1Ev=0x%s" % (ln, E, ctor[4:]))
    elif kind == "vc":
        if len(mid) != 2:
            return None
        ctor, copy = mid
        L.append("struct %s {\n    %s();\n    virtual ~%s();\n    char m_d[%d];\n};" % (E, E, E, size - 4))
        syms.append("_ZN%d%sC1Ev=0x%s" % (ln, E, ctor[4:]))
    else:
        return None
    syms.append("_Z10hbListCopyI%d%sEvPT_PKS1_i=0x%s" % (ln, E, copy[4:]))
    syms.append("_ZN7CHBListI%d%sE6insertEiiPKS0_=0x%s" % (ln, E, a))
    L.append("template void CHBList<%s>::insert(int index, int n, const %s *values);" % (E, E))
    return "\n".join(L), syms


APPEND = {}
for f in sorted(glob.glob(d + "FUN_*.S")):
    t = open(f).read()
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)
    ins = [l for l in t.split("\n") if l.startswith("\t.short")]
    if len(ins) == 12 and len(pool) >= 1 and pool[0] in ("FUN_" + a for a in feat) and "mov #1,r6" in t:
        APPEND[pool[0][4:]] = os.path.basename(f)[4:12]


def build(items, path, appends=True):
    allsyms = []
    extra = []
    for a, t, s in items:
        allsyms += s
        if appends and a in APPEND:
            E = "I" + a
            allsyms.append("_ZN7CHBListI%d%sE6appendERKS0_=0x%s" % (len(E), E, APPEND[a]))
            extra.append("template void CHBList<%s>::append(const %s &value);" % (E, E))
    body = FLAGS + "/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 %s */\n#include \"CHBList.h\"\n\n" % " ".join(allsyms)
    if extra:
        body += "template <class T> void CHBList<T>::append(const T &value)\n{\n    insert(m_count, 1, &value);\n}\n\n"
    body += "\n\n".join(t + ("\n" + extra[[x for x in range(0)] and 0] if False else "") for _, t, _ in items) + "\n"
    body += "\n".join(extra) + "\n"
    open(path, "w").write(body)


remaining = dict(feat)
matched = {}
import itertools
KINDS = ["pod", "op", "opv", "cd", "cdo", "cod", "vco", "vc"] + ["p:" + "".join(p) for p in itertools.permutations("ckd")] + ["p:" + "".join(p) for p in itertools.permutations("ckdo")] + ["p:" + "".join(p) for p in itertools.permutations("cko")] + ["p:ck", "p:kc", "p:k"]
if os.environ.get("GEN_KINDS"):
    KINDS = os.environ["GEN_KINDS"].split(",")
for kind in KINDS:
    items = []
    for a, ft in remaining.items():
        r = emit(a, ft, kind)
        if r:
            items.append((a, r[0], r[1]))
    if not items:
        continue
    build(items, "out/ins_try.cc")
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check("out/ins_try.cc", None, True)
    out = buf.getvalue()
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
    if "rror" in out and not bad:
        print(kind, "ERR", out[:800])
        continue
    good = [x for x in items if x[0] not in bad]
    print(kind, len(items), len(good))
    for x in good:
        matched[x[0]] = x
        del remaining[x[0]]
print("matched", len(matched), "of", len(feat))
build([matched[a] for a in sorted(matched)], "out/ins_try2.cc")
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/ins_try2.cc", None, True)
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", buf.getvalue()))
for a, ap in list(APPEND.items()):
    if ap in bad:
        del APPEND[a]
print("appends", len(APPEND), "dropped", sorted(bad))
build([matched[a] for a in sorted(matched)], sys.argv[1])
