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
    if t.count("\t.short") != 34:
        continue
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)
    if "FUN_08079758" not in pool or "FUN_0807970c" not in pool or "FUN_08079ddc" not in pool:
        continue
    ins = dis(int(a, 16))
    txt = "\n".join(ins)
    m = re.search(r"mov\.l 0x[0-9a-f]+,r5 = ([0-9a-f]+)\njsr @r1", txt)
    f0 = re.search(r"mov\.l 0x[0-9a-f]+,r0 = ([0-9a-f]+)\nmov r8,r4\njsr @r0\nadd #124,r8", txt)
    s = re.search(r"mov\.l 0x[0-9a-f]+,r5 = ([0-9a-f]+)\njsr @r1\nmov r0,r6", txt)
    d = re.search(r"mov\.l @\((\d+),r8\),r4\ntst r4,r4\nbt 0x[0-9a-f]+\nmov\.l 0x[0-9a-f]+,r1 = ([0-9a-f]+)", txt)
    if not (m and f0 and s and d):
        continue
    n += 1
    sl = [p for p in pool if p.startswith("s_")]
    sym = sl[0] if sl else "d_0" + s.group(1)
    body = ('extern const CHBTraceInfo trace%s __asm__("d_%s");\nextern const char msg%s[] __asm__("%s");\n\nstruct Y%s {\n    void destroy() __asm__("FUN_%s");\n};\n\n'
            'struct S%s {\n    void f() __asm__("FUN_%s");\n    int name() __asm__("FUN_%s");\n'
            '    struct Sub { char m_pad[%s]; Y%s *m_y; };\n    Sub &sub() { return *(Sub *)((char *)this + 124); }\n};\n\n'
            'void S%s::f()\n{\n    CHBTrace trace(&trace%s);\n    trace.info(msg%s, name());\n    if (sub().m_y)\n        sub().m_y->destroy();\n}\n\n') % (
        a, m.group(1).zfill(8), a, sym, a, d.group(2).zfill(8), a, a, f0.group(1).zfill(8), d.group(1), a, a, a, a)
    open("out/g34_try.cc", "w").write(HEAD + body)
    if clscheck.check("out/g34_try.cc", None, False):
        good.append(body)
    else:
        print("FAIL", a)
open(out, "w").write(HEAD + "".join(good))
print(len(good), "of", n)
