"""Generate hb/assignSwapAll.cc: copy-and-swap operator= bodies (`if (this != &o) { T tmp(o); swap(tmp); } return *this;`) whose temporary size comes from the frame and whose constructor, swap and destructor come from the pool. Keeps only functions that match. Run in nix develop: genassignswap.py <out.cc>"""
import glob, os, re, sys
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */\n"
SHAPE = ["mov.l r8,@-r15", "cmp/eq r5,r4", "mov.l r14,@-r15", "mov r4,r8", "sts.l pr,@-r15"]


def cand(path, a):
    t = open(path).read()
    ins = []
    for l in t.split("\n"):
        if l.startswith("\t.short"):
            m = re.search(r"! [0-9a-f]{8} (.*)$", l)
            ins.append(re.sub(r"\s+", " ", m.group(1).split(" !")[0]).strip())
    if ins[:5] != SHAPE or len(ins) != 25:
        return None
    m = re.fullmatch(r"add #-(\d+),r15", ins[5])
    if not m or not ins[6].startswith("bt.s "):
        return None
    n = int(m.group(1))
    pool = [p for p in re.findall(r"\.(?:u)?a?long (\S+)\t", t)]
    if len(pool) != 3 or not all(p.startswith("FUN_") for p in pool):
        return None
    ctor, swap, dtor = pool
    E = "E" + a
    ln = len(E)
    body = ("struct %s {\n    %s(const %s &o);\n    ~%s();\n    void swap(%s &o) __asm__(\"%s\");\n"
            "    %s &operator=(const %s &o) __asm__(\"FUN_%s\");\n    char m_d[%d];\n};\n\n"
            "%s &%s::operator=(const %s &o)\n{\n    if (this != &o) {\n        %s tmp(o);\n        swap(tmp);\n    }\n    return *this;\n}\n"
            % (E, E, E, E, E, swap, E, E, a, n, E, E, E, E))
    syms = "_ZN%d%sC1ERKS_=0x%s _ZN%d%sD1Ev=0x%s" % (ln, E, ctor[4:], ln, E, dtor[4:])
    return body, syms


items = []
for f in sorted(glob.glob(d + "FUN_*.S")):
    a = os.path.basename(f)[4:12]
    try:
        c = cand(f, a)
    except Exception:
        c = None
    if c:
        items.append((a, c))
print(len(items), "candidates")
good = []
for a, (b, s) in items:
    open("out/as_try.cc", "w").write(HEAD + "/* asmtree-syms: %s */\n\n" % s + b)
    if clscheck.check("out/as_try.cc", None, False):
        good.append((b, s))
        print("ok", a)
open(sys.argv[1], "w").write(HEAD + "/* asmtree-syms: %s */\n\n" % " ".join(s for b, s in good) + "\n".join(b for b, s in good))
print(len(good), "of", len(items))
