import os
import re, sys
sys.path.insert(0, "tools")
import clscheck
from gensphsetter import dis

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
    k = t.count("\t.short")
    if not (30 <= k <= 200):
        continue
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)
    if "FUN_08079758" not in pool or "FUN_08079ddc" not in pool or "FUN_0807970c" not in pool or "FUN_086fcfd8" not in pool:
        continue
    others = [p for p in pool if p not in ("FUN_08079758", "FUN_0807970c", "FUN_08079ddc", "FUN_086fcfd8")]
    if not others or not others[0].startswith("0x") or not others[1].startswith("s_"):
        continue
    if any(not (p.startswith("0x8") or p.startswith("0xc")) for p in others[2:]):
        continue
    info, msg = others[0], others[1]
    ids = [int(p, 16) for p in others[2:]]
    ins = dis(int(a, 16))
    txt = "\n".join(ins)
    sl = re.findall(r"mov\.l @\((\d+),r1\),r1\njsr @r1", txt)
    if len(sl) != len(ids) or len(set(sl)) != 1 or k != 27 + 5 * len(ids):
        continue
    slot = int(sl[0]) // 4
    n += 1
    virt = "".join("    virtual void v%d();\n" % i for i in range(slot))
    calls = "".join("    notify(0x%08x);\n" % i for i in ids)
    body = ('extern const CHBTraceInfo trace%s __asm__("d_0%s");\nextern const char msg%s[] __asm__("%s");\n\nstruct S%s {\n%s    virtual void notify(unsigned id);\n    void f() __asm__("FUN_%s");\n    int name() __asm__("FUN_086fcfd8");\n};\n\n'
            'void S%s::f()\n{\n    CHBTrace trace(&trace%s);\n    trace.info(msg%s, name());\n%s}\n\n') % (a, info[3:], a, msg, a, virt, a, a, a, a, calls)
    open("out/gvc_try.cc", "w").write(HEAD + body)
    if clscheck.check("out/gvc_try.cc", None, False):
        good.append(body)
    else:
        print("FAIL", a, k)
open(out, "w").write(HEAD + "".join(good))
print(len(good), "of", n)
