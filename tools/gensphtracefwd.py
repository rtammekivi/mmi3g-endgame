import os
import re, sys
sys.path.insert(0, "tools")
import clscheck

A = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

"""
out = sys.argv[1]
good = []
n = 0
for a in open(sys.argv[2]).read().split():
    t = open(A + "FUN_" + a + ".S").read()
    if t.count("\t.short") != 24:
        continue
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)
    if "FUN_08079758" not in pool or "FUN_0807970c" not in pool or len(pool) != 4:
        continue
    cal = [p for p in pool if p.startswith("FUN_") and p not in ("FUN_08079758", "FUN_0807970c")]
    tr = [p for p in pool if p.startswith("0x")]
    if len(cal) != 1 or len(tr) != 1:
        continue
    n += 1
    body = 'extern const CHBTraceInfo trace%s __asm__("d_0%s");\n\nstruct R%s {\n};\n\nstruct S%s {\n    R%s *f(R%s *p) __asm__("FUN_%s");\n    static R%s *callee(R%s *p) __asm__("%s");\n};\n\nR%s *S%s::f(R%s *p)\n{\n    CHBTrace trace(&trace%s);\n    return callee(p);\n}\n\n' % (a, tr[0][3:], a, a, a, a, a, a, a, cal[0], a, a, a, a)
    open("out/g24_try.cc", "w").write(HEAD + body)
    if clscheck.check("out/g24_try.cc", None, False):
        good.append(body)
    else:
        print("FAIL", a)
open(out, "w").write(HEAD + "".join(good))
print(len(good), "of", n)
