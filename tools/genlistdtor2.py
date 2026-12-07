"""Generate a source with CHBList<T>::~CHBList instances whose element has a plain out-of-line destructor (element destructor loop, delete[], destructor on m_default). Element size and destructor come from the asm tree; keeps only functions that match. Run from the repo root inside nix develop: tools/genlistdtor.py <out.cc>"""
"""Generate a source with CHBList<T>::~CHBList instances whose element has a virtual destructor (delete[] loop calling slot 0, then the element destructor on m_default). Element size and destructor come from the asm tree; keeps only functions that match. Run from the repo root inside nix develop: tools/genlistdtor.py <out.cc>"""
import glob, re, os, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else None
FLAGS = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
feat = {}
for f in sorted(glob.glob(d + "FUN_*.S")):
    addr = os.path.basename(f)[4:12]
    if GEN_ONLY is not None and addr not in GEN_ONLY:
        continue
    t = open(f).read()
    pool = re.findall(r"\.(?:u)?a?long (\w+)", t)
    pool = pool[:2]
    if len(pool) != 2 or pool[1] != "FUN_0807e79c" or not pool[0].startswith("FUN_"):
        continue
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if len(ins) != 41 and len(ins) != 40:
        continue
    size = None
    for i, l in enumerate(ins):
        m = re.match(r"mov #(\d+),r1$", l)
        if m and "mul.l" in ins[i + 1]:
            size = int(m.group(1))
    if size is None:
        continue
    feat[addr] = (size, pool[0][4:])


def build(items, path):
    syms = ["_ZdaPv=0x0807e79c"]
    body = ""
    for a in items:
        size, dt = feat[a]
        E = "E" + a
        E = "E" + dt
        syms.append("_ZN%d%sD1Ev=0x%s" % (len(E), E, dt))
        syms.append("_ZN7CHBListI%d%sED1Ev=0x%s" % (len(E), E, a))
        body += "struct %s {\n    ~%s();\n    int m[%d];\n};\n\ntemplate CHBList<%s>::~CHBList();\n\n" % (E, E, size // 4, E)
    open(path, "w").write(FLAGS + "/* asmtree-syms: %s */\n#define CHBLIST_CTOR_OUT_OF_LINE\n#include \"CHBList.h\"\n\n" % " ".join(syms) + body)


items = sorted(feat)
build(items, "out/dt2_try.cc")
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/dt2_try.cc", None, True)
out = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
if "error" in out and not bad:
    print(out[:1000]); sys.exit(1)
good = [a for a in items if a not in bad]
print("tried", len(items), "ok", len(good), "bad", sorted(bad))
build(good, sys.argv[1])
