"""Generate static initializers that register an event info and an event creator: genstaticpair2.py <out.cc> <addresses file or comma list> (label = file address - 4). Keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void eventInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void eventInfoFini(const CHBTraceInfo *info) __asm__("FUN_08084e30");
void eventCreatorInit(const CHBTraceInfo *info, const char *name, void *creator) __asm__("FUN_0807c900");
void eventCreatorFini(const CHBTraceInfo *info) __asm__("FUN_0807c94c");

"""
SIG = ["0x0000ffff", "FUN_08084e20", None, None, "FUN_0807c900", None, None, "FUN_0807c94c", "FUN_08084e30"]


def sym(p):
    if p.startswith(("d_", "s_", "FUN_")):
        return p
    return "d_0" + p[3:]


items = []
for a in addrs:
    try:
        t = open(D + "FUN_%s.S" % a).read()
    except OSError:
        continue
    vals = []
    for m in re.finditer(r"mov\.l 0x[0-9a-f]+,r\d+ ! ([0-9a-f]+)", t):
        v = int(m.group(1), 16)
        if v not in vals:
            vals.append(v)
    pool = [("FUN_%08x" % v) if 0x8000000 <= v < 0x93caf60 else "0x%08x" % v for v in vals]
    if len(pool) != len(SIG) or any(s and s != p for s, p in zip(SIG, pool)):
        continue
    ta, nm, tb, cr = sym(pool[2]), pool[3], sym(pool[5]), pool[6]
    if nm.startswith("0x"):
        nm = "s_" + nm[2:]
    if cr.startswith("0x"):
        cr = "FUN_" + cr[2:]
    if not nm.startswith("s_") or not cr.startswith("FUN_"):
        continue
    first = re.search(r"\.short 0x[0-9a-f]{4}\t! [0-9a-f]{8} (.*)", t).group(1)
    lab = "%08x" % (int(a, 16) - (0 if first == "mov.l r8,@-r15" else 4))
    b = 'extern const CHBTraceInfo traceE%sA __asm__("%s");\nextern const CHBTraceInfo traceE%sB __asm__("%s");\n' % (a, ta, a, tb)
    b += 'extern const char nameE%s[] __asm__("%s");\nextern char creatorE%s[] __asm__("%s");\n' % (a, nm, a, cr)
    b += 'void staticInitE%s(int initialize, int priority) __asm__("FUN_%s");\n\n' % (a, lab)
    b += ("void staticInitE%s(int initialize, int priority)\n{\n    int k = 0xffff;\n    int g = priority == k && initialize == 1;\n"
          "    if (int c = g)\n        eventInfoInit(&traceE%sA, nameE%s);\n    if (int c = g)\n"
          "        eventCreatorInit(&traceE%sB, nameE%s, creatorE%s);\n    g = priority == k && initialize == 0;\n"
          "    if (int c = g)\n        eventCreatorFini(&traceE%sB);\n    if (int c = g)\n        eventInfoFini(&traceE%sA);\n}\n\n") % ((a,) * 8)
    items.append((a, lab, b))
open(out, "w").write(HEAD + "".join(b for _, _, b in items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(out, None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
good = items if os.environ.get("ALL") else [x for x in items if x[1] not in bad]
open(out, "w").write(HEAD + "".join(b for _, _, b in good))
print("matched", len(good), "of", len(items))
