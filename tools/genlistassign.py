"""Generate a source with CHBList<T>::operator= instances (copy construct a temporary, swap, destroy it) whose element type has out-of-line list members. Size and callees come from the asm tree; keeps only functions that match. Run from the repo root inside nix develop: tools/genlistassign.py <out.cc>"""
import glob, re, os, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else None
FLAGS = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
feat = {}
for f in sorted(glob.glob(d + "FUN_*.S")):
    addr = os.path.basename(f)[4:12]
    if GEN_ONLY is not None and addr not in GEN_ONLY:
        continue
    t = open(f).read()
    pool = re.findall(r"\.(?:u)?a?long (\w+)", t)
    if len(pool) != 3 or not all(p.startswith("FUN_") for p in pool):
        continue
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if len(ins) != 25 or ins[1] != "cmp/eq r5,r4":
        continue
    m = re.search(r"add #-(\d+),r15", " ".join(ins))
    feat[addr] = (pool, int(m.group(1)) - 12)


def emit(a):
    (cc, sw, dt), size = feat[a]
    E = "E" + a
    return "struct %s { char m[%d]; };\n\ntemplate <> CHBList<%s>::CHBList(const CHBList &other);\ntemplate <> CHBList<%s>::~CHBList();\ntemplate <> void CHBList<%s>::swap(CHBList &other);\n\ntemplate <class T> CHBList<T> &CHBList<T>::operator=(const CHBList &other)\n{\n    if (this != &other) {\n        CHBList tmp(other);\n        swap(tmp);\n    }\n    return *this;\n}\n\ntemplate CHBList<%s> &CHBList<%s>::operator=(const CHBList &other);\n\n" % (E, size, E, E, E, E, E)


def syms(items):
    s = ["_ZdaPv=0x0807e79c", "_Znaj=0x0807e760"]
    for a in items:
        (cc, sw, dt), size = feat[a]
        E = "E" + a
        n = len(E)
        s.append("_ZN7CHBListI%d%sEC1ERKS1_=0x%s" % (n, E, cc[4:]))
        s.append("_ZN7CHBListI%d%sED1Ev=0x%s" % (n, E, dt[4:]))
        s.append("_ZN7CHBListI%d%sE4swapERS1_=0x%s" % (n, E, sw[4:]))
        s.append("_ZN7CHBListI%d%sEaSERKS1_=0x%s" % (n, E, a))
    return " ".join(s)


def write(items, path):
    body = ""
    seen = False
    for a in items:
        e = emit(a)
        if seen:
            e = e.replace("template <class T> CHBList<T> &CHBList<T>::operator=(const CHBList &other)\n{\n    if (this != &other) {\n        CHBList tmp(other);\n        swap(tmp);\n    }\n    return *this;\n}\n\n", "")
        seen = True
        body += e
    head = "template <class T> CHBList<T> &CHBList<T>::operator=(const CHBList &other)\n{\n    if (this != &other) {\n        CHBList tmp(other);\n        swap(tmp);\n    }\n    return *this;\n}\n\n"
    open(path, "w").write(FLAGS + "/* asmtree-syms: %s */\n#define CHBLIST_CTOR_OUT_OF_LINE\n#include \"CHBList.h\"\n\n" % syms(items) + head + body.replace(head, ""))


items = sorted(feat)
write(items, "out/as_try.cc")
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/as_try.cc", None, True)
out = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
if "rror" in out and not bad:
    print(out[:2500]); sys.exit(1)
good = [a for a in items if a not in bad]
print("tried", len(items), "ok", len(good), "bad", sorted(bad))
write(good, sys.argv[1])
