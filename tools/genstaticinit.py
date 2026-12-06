"""Generate trace/event info static initializers: genstaticinit.py <out.cc> <comma separated addresses> (the C label is the asm address minus 4)."""
import re, sys, os
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = sys.argv[2].split(",")
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBTrace.h"

void traceInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_080795a8");
void traceInfoFini(const CHBTraceInfo *info) __asm__("FUN_08079644");
void eventInfoInit(const CHBTraceInfo *info, const char *name) __asm__("FUN_08084e20");
void eventInfoFini(const CHBTraceInfo *info) __asm__("FUN_08084e30");

"""
body = HEAD
for a in addrs:
    t = open(D + "FUN_%s.S" % a).read()
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)
    ev = "FUN_08084e20" in pool
    fn = "event" if ev else "trace"
    tr = next(p for p in pool if re.match(r"(d|s)_09d", p) or p.startswith("0x09d"))
    nm = next(p for p in pool if p.startswith("s_"))
    trs = tr if tr.startswith(("d_", "s_")) else "d_0" + tr[3:]
    lab = "%08x" % (int(a, 16) - 4)
    body += 'extern const CHBTraceInfo trace%s __asm__("%s");\nextern const char name%s[] __asm__("%s");\n' % (a, trs, a, nm)
    body += 'void staticInit%s(int initialize, int priority) __asm__("FUN_%s");\n\n' % (a, lab)
    body += "void staticInit%s(int initialize, int priority)\n{\n    int k = 0xffff;\n    int g = priority == k && initialize == 1;\n    if (int c = g)\n        %sInfoInit(&trace%s, name%s);\n    g = priority == k && initialize == 0;\n    if (int c = g)\n        %sInfoFini(&trace%s);\n}\n\n" % (a, fn, a, a, fn, a)
open(out, "w").write(body)
print(clscheck.check(out, None, True))
