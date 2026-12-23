"""Generate the pair trace-info static initializers (init A, init B when initialize == 1; fini B, fini A when initialize == 0, priority 0xffff) from the asm tree; keeps only functions that match. Usage inside nix develop: GEN_ONLY=<addr list> genstaticpair.py <out.cc>"""
import re, os, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = open(os.environ["GEN_ONLY"]).read().split()
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb  */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");

"""
R = r"mov\.l 0x[0-9a-f]+,r%s ! ([0-9a-f]+)"
feat = {}
for a in GEN_ONLY:
    t = open(d + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if len(ins) != 56:
        continue
    x = "\n".join(ins)
    try:
        m = re.search(R % "1" + "\n" + R % "4" + "\n" + R % "5" + "\njsr @r1\nnop\ntst r8,r8\nbt\.s [0-9a-fx]+\ntst r10,r10\n" + R % "1" + "\n" + R % "4" + "\n" + R % "5", x)
        init, ia, sa, ib, sb = m.group(1), m.group(2), m.group(3), m.group(5), m.group(6)
        if m.group(4) != init:
            continue
    except AttributeError:
        print("parse fail", a)
        continue
    feat[a] = (ia, sa, ib, sb)


def sym(x):
    return ("s_" if x[:4] in ("096f", "0965", "0966", "0967") or x.startswith("0950") else "d_") + x.zfill(8)


def build(items, path):
    s = HEAD
    for a in items:
        ia, sa, ib, sb = feat[a]
        s += """extern const CHBTraceInfo traceA%(a)s __asm__("d_%(ia)s");
extern const char nameA%(a)s[] __asm__("s_%(sa)s");
extern const CHBTraceInfo traceB%(a)s __asm__("d_%(ib)s");
extern const char nameB%(a)s[] __asm__("s_%(sb)s");
void staticInit%(a)s(int initialize, int priority) __asm__("FUN_%(a)s");

void staticInit%(a)s(int initialize, int priority)
{
    int k = 0xffff;
    int g = priority == k && initialize == 1;
    if (int c = g)
        traceInfoInit(&traceA%(a)s, nameA%(a)s);
    if (int c = g)
        traceInfoInit(&traceB%(a)s, nameB%(a)s);
    g = priority == k && initialize == 0;
    if (int c = g)
        traceInfoFini(&traceB%(a)s);
    if (int c = g)
        traceInfoFini(&traceA%(a)s);
}

""" % dict(a=a, ia=ia.zfill(8), sa=sa.zfill(8), ib=ib.zfill(8), sb=sb.zfill(8))
    open(path, "w").write(s)


items = sorted(feat)
build(items, "out/fp_try.cc")
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/fp_try.cc", None, True)
out = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
if "rror" in out and not bad:
    print(out[:2500])
    sys.exit(1)
good = [a for a in items if a not in bad]
print("candidates", len(items), "matched", len(good), "differ", sorted(bad))
if good:
    build(good, sys.argv[1])
