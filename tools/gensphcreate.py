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
    if t.count("\t.short") != 36:
        continue
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)
    if "FUN_08079758" not in pool or "FUN_0807970c" not in pool:
        continue
    ins = dis(int(a, 16))
    txt = "\n".join(ins)
    m = re.search(r"mov\.l 0x[0-9a-f]+,r5 = ([0-9a-f]+)", txt)
    f0 = re.search(r"mov\.l 0x[0-9a-f]+,r0 = ([0-9a-f]+)\njsr @r0\nmov r8,r4\nmov r0,r4\nmov\.l 0x[0-9a-f]+,r0 = ([0-9a-f]+)", txt)
    o = re.search(r"mov\.w 0x[0-9a-f]+,r1 = ([0-9a-f]+)", txt)
    f2 = re.search(r"mov\.l 0x[0-9a-f]+,r1 = ([0-9a-f]+)\njsr @r1\nmov\.l r0,@\((\d+),r9\)", txt)
    if not (m and f0 and o and f2):
        continue
    n += 1
    body = ('extern const CHBTraceInfo trace%s __asm__("d_%s");\n\nstruct Y%s {\n};\n\nstruct X%s {\n};\n\nstruct S%s {\n    void f() __asm__("FUN_%s");\n'
            '    X%s *base() __asm__("FUN_%s");\n    static Y%s *make(X%s *x) __asm__("FUN_%s");\n    void init() __asm__("FUN_%s");\n'
            '    struct Sub { char m_pad[%s]; Y%s *m_y; };\n    Sub &sub() { return *(Sub *)((char *)this + 124); }\n};\n\n'
            'void S%s::f()\n{\n    CHBTrace trace(&trace%s);\n    Y%s *y = make(base());\n    ((S%s *)((char *)this + %d))->init();\n}\n\n') % (
        a, m.group(1).zfill(8), a, a, a, a, a, f0.group(1).zfill(8), a, a, f0.group(2).zfill(8), f2.group(1).zfill(8), f2.group(2), a,
        a, a, a, a, int(o.group(1), 16))
    body = body.replace("    Y%s *y = make(base());\n    ((S%s *)((char *)this + %d))->init();" % (a, a, int(o.group(1), 16)),
                        "    sub().m_y = make(base());\n    ((S%s *)((char *)this + %d))->init();" % (a, int(o.group(1), 16)))
    open("out/g36_try.cc", "w").write(HEAD + body)
    if clscheck.check("out/g36_try.cc", None, False):
        good.append(body)
    else:
        print("FAIL", a)
open(out, "w").write(HEAD + "".join(good))
print(len(good), "of", n)
