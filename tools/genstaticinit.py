"""Generate trace/event info static initializers: genstaticinit.py <out.cc> <comma separated addresses> (the C label is the asm address minus 4)."""
import re, sys, os
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb @EXTRA@ */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void eventInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void eventInfoFini(const CHBTraceInfo *info) __asm__("FUN_08084e30");

"""
HEAD = HEAD.replace("@EXTRA@ ", os.environ.get("EXTRA_FLAGS", "") + " ").replace("@EXTRA@", "")
items = []
for a in addrs:
    try:
        t = open(D + "FUN_%s.S" % a).read()
    except OSError:
        continue
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)
    ev = "FUN_08084e20" in pool
    fn = "event" if ev else "trace"

    def val(p):
        m = re.match(r"(?:d_|s_|0x)0?([0-9a-f]{7})$", p)
        return int(m.group(1), 16) if m else None

    tr = next((p for p in pool if val(p) is not None and val(p) >= 0x09a2acd4), None)
    nm = next((p for p in pool if p.startswith("s_")), None)
    if tr is None or nm is None:
        continue
    trs = tr if tr.startswith(("d_", "s_")) else "d_0" + tr[3:]
    lab = "%08x" % (int(a, 16) - 4)
    b = 'extern const CHBTraceInfo trace%s __asm__("%s");\nextern const char name%s[] __asm__("%s");\n' % (a, trs, a, nm)
    b += 'void staticInit%s(int initialize, int priority) __asm__("FUN_%s");\n\n' % (a, lab)
    b += "void staticInit%s(int initialize, int priority)\n{\n    int k = 0xffff;\n    int g = priority == k && initialize == 1;\n    if (int c = g)\n        %sInfoInit(&trace%s, name%s);\n    g = priority == k && initialize == 0;\n    if (int c = g)\n        %sInfoFini(&trace%s);\n}\n\n" % (a, fn, a, a, fn, a)
    items.append((a, lab, b))
import io, contextlib
open(out, "w").write(HEAD + "".join(b for _, _, b in items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(out, None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
good = [x for x in items if x[1] not in bad]
open(out, "w").write(HEAD + "".join(b for _, _, b in good))
print("matched", len(good), "of", len(items))
