import os
import re, sys
sys.path.insert(0, "tools")
import clscheck
from gensphsetter import dis

HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

"""
out = sys.argv[1]
good = []
n = 0
A = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
for a in open(sys.argv[2]).read().split():
    t = open(A + "FUN_" + a + ".S").read()
    if t.count("\t.short") != 81:
        continue
    if "FUN_08079758" not in t or "FUN_08084cfc" not in t:
        continue
    ins = dis(int(a, 16))
    txt = "\n".join(ins)
    g = lambda r: re.search(r, txt)
    info = g(r"mov\.l 0x[0-9a-f]+,r5 = ([0-9a-f]+)\njsr @r1")
    st = g(r"mov\.l @\((\d+),r8\),r1\ntst r1,r1\nbf")
    ln = g(r"mov\.w 0x[0-9a-f]+,r4 = ([0-9a-f]+)\nmov\.l 0x[0-9a-f]+,r5 = ([0-9a-f]+)")
    A_ = g(r"mov\.l 0x[0-9a-f]+,r0 = ([0-9a-f]+)\nmov r9,r4\nmov r10,r5\nmov\.l 0x[0-9a-f]+,r11 = ([0-9a-f]+)")
    v = g(r"mov\.l 0x[0-9a-f]+,r12 = ([0-9a-f]+)")
    o = g(r"mov\.w 0x[0-9a-f]+,r1 = ([0-9a-f]+)\nmov r10,r5\nadd r1,r6\nmov\.l 0x[0-9a-f]+,r1 = ([0-9a-f]+)")
    m = re.findall(r"mov\.l 0x[0-9a-f]+,r5 = ([0-9a-f]+)\nmov r8,r6", txt)
    if not (info and st and ln and A_ and v and o and len(m) == 2):
        continue
    n += 1
    body = ('extern const CHBTraceInfo trace%s __asm__("d_%s");\nextern const char file%s[] __asm__("s_%s");\nextern const char msgA%s[] __asm__("s_%s");\nextern const char msgB%s[] __asm__("s_%s");\n\n'
            'struct P%s {\n};\n\nstruct Y%s {\n    void put(P%s *p, void *q) __asm__("FUN_%s");\n};\n\n'
            'struct S%s {\n    void f(P%s *p) __asm__("FUN_%s");\n    int test(P%s *p, int z) __asm__("FUN_%s");\n    int name() __asm__("FUN_%s");\n    int value(P%s *p) __asm__("FUN_%s");\n'
            '    struct Sub { char m_pad[%s]; Y%s *m_y; };\n    Sub &sub() { return *(Sub *)((char *)this + 124); }\n};\n\n'
            'void S%s::f(P%s *p)\n{\n    CHBTrace trace(&trace%s);\n    if (!sub().m_y)\n        hbAssertFailed(%d, file%s);\n    if (!test(p, 0)) {\n        sub().m_y->put(p, (char *)this + %d);\n        int n = name();\n        trace.info(msgA%s, n, value(p));\n    } else {\n        int n = name();\n        trace.info(msgB%s, n, value(p));\n    }\n}\n\n') % (
        a, info.group(1).zfill(8), a, ln.group(2).zfill(8), a, m[0].zfill(8), a, m[1].zfill(8),
        a, a, a, o.group(2).zfill(8),
        a, a, a, a, A_.group(1).zfill(8), A_.group(2).zfill(8), a, v.group(1).zfill(8),
        st.group(1), a,
        a, a, a, int(ln.group(1), 16), a, int(o.group(1), 16), a, a)
    open("out/g81_try.cc", "w").write(HEAD + body)
    if clscheck.check("out/g81_try.cc", None, False):
        good.append(body)
    else:
        print("FAIL", a)
open(out, "w").write(HEAD + "".join(good))
print(len(good), "of", n)
