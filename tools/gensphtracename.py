import os
import re, sys
sys.path.insert(0, "tools")
import clscheck

HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

"""
out = sys.argv[1]
good = []
n = 0
A = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
for a in open(sys.argv[2]).read().split():
    t = open(A + "FUN_" + a + ".S").read()
    if t.count("\t.short") != 27:
        continue
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)
    if "FUN_08079758" not in pool or "FUN_08079ddc" not in pool or "FUN_0807970c" not in pool:
        continue
    others = [p for p in pool if p not in ("FUN_08079758", "FUN_0807970c", "FUN_08079ddc")]
    if len(others) != 3:
        continue
    info, name, msg = others
    if not (info.startswith("0x") and name.startswith("FUN_") and msg.startswith("s_")):
        continue
    n += 1
    body = ('extern const CHBTraceInfo trace%s __asm__("d_0%s");\nextern const char msg%s[] __asm__("%s");\n\nstruct S%s {\n    void f() __asm__("FUN_%s");\n    int name() __asm__("%s");\n};\n\n'
            'void S%s::f()\n{\n    CHBTrace trace(&trace%s);\n    trace.info(msg%s, name());\n}\n\n') % (a, info[3:], a, msg, a, a, name, a, a, a)
    open("out/g27_try.cc", "w").write(HEAD + body)
    if clscheck.check("out/g27_try.cc", None, False):
        good.append(body)
    else:
        print("FAIL", a)
open(out, "w").write(HEAD + "".join(good))
print(len(good), "of", n)
