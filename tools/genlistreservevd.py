"""Generate a source with CHBList<T>::reserve instances whose element has a virtual destructor and a constructor (new[] with constructor loop, hbListCopy, delete[] loop). Size, constructor and copy come from the asm tree; keeps only functions that match. Run from the repo root inside nix develop: tools/genlistreservevd.py <out.cc>"""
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
    if pool != ["FUN_0807e760", pool[1] if len(pool) > 1 else "", pool[2] if len(pool) > 2 else "", "FUN_0807e79c"] or len(pool) != 4:
        continue
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    size = None
    for l in ins:
        m = re.match(r"mov #(\d+),r1$", l)
        if m:
            size = int(m.group(1)); break
    if size is None:
        continue
    feat[addr] = (size, pool[1][4:], pool[2][4:])


def emit(a):
    size, ctor, copy = feat[a]
    E = "E" + a
    return "struct %s {\n    %s();\n    virtual ~%s();\n    int m[%d];\n};\n\ntemplate <> void hbListCopy<%s>(%s *dst, const %s *src, int n);\ntemplate void CHBList<%s>::reserve(int n);\n\n" % (E, E, E, (size - 4) // 4, E, E, E, E)


def syms(items):
    s = ["_ZdaPv=0x0807e79c", "_Znaj=0x0807e760"]
    for a in items:
        size, ctor, copy = feat[a]
        E = "E" + a
        n = len(E)
        s.append("_ZN%d%sC1Ev=0x%s" % (n, E, ctor))
        s.append("_Z10hbListCopyI%d%sEvPT_PKS1_i=0x%s" % (n, E, copy))
        s.append("_ZN7CHBListI%d%sE7reserveEi=0x%s" % (n, E, a))
    return " ".join(s)


def write(items, path):
    open(path, "w").write(FLAGS + "/* asmtree-syms: %s */\n#define CHBLIST_CTOR_OUT_OF_LINE\n#include \"CHBList.h\"\n\n" % syms(items) + "".join(emit(a) for a in items))


items = sorted(feat)
write(items, "out/rv_try.cc")
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/rv_try.cc", None, True)
out = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
if "error" in out and not bad:
    print(out[:1500]); sys.exit(1)
good = [a for a in items if a not in bad]
print("tried", len(items), "ok", len(good), "bad", sorted(bad))
write(good, sys.argv[1])
