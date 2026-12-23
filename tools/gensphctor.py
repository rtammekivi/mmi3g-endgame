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


def d(tok):
    return "d_0" + tok[3:] if tok.startswith("0x") else tok


for a in open(sys.argv[2]).read().split():
    t = open(A + "FUN_" + a + ".S").read()
    if t.count("\t.short") != 65:
        continue
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)
    if "FUN_08079758" not in pool or "FUN_08079ddc" not in pool:
        continue
    others = [p for p in pool if p not in ("FUN_08079758", "FUN_0807970c", "FUN_08079ddc")]
    if len(others) != 11:
        continue
    sh, s1, base, s2, f1, f2, v0, v1, info, name, msg = others
    if not (s1.startswith("s_") and s2.startswith("s_") and msg.startswith("s_")):
        continue
    ins = dis(int(a, 16))
    txt = "\n".join(ins)
    k = re.search(r"mov #(\d+),r5", txt)
    o = re.findall(r"mov\.w 0x[0-9a-f]+,r\d+ = ([0-9a-f]+)", txt)
    ad = re.findall(r"add #(\d+),r1$", txt, re.M)
    if not k or len(o) != 2 or ad[:2] != ["92", "20"]:
        continue
    n += 1
    nm = a
    body = ('extern const CHBTraceInfo trace%s __asm__("%s");\nextern const char str1%s[] __asm__("%s");\nextern const char str2%s[] __asm__("%s");\nextern const char msg%s[] __asm__("%s");\n'
            'extern char vt0%s[] __asm__("%s");\nextern char vt1%s[] __asm__("%s");\n\n'
            'void base%s(char *self, int kind, int a, const char *s2, const char *s1, int b, int c) __asm__("%s");\nvoid init94%s(char *p) __asm__("%s");\nvoid inita4%s(char *p) __asm__("%s");\nint name%s(char *self) __asm__("%s");\n\n'
            'void ctor%s(char *self, int a, int b, int c) __asm__("FUN_%s");\n\n'
            'void ctor%s(char *self, int a, int b, int c)\n{\n    base%s(self, %s, a, str2%s, str1%s, b, c);\n    char *p9 = self + 0x%s;\n    init94%s(p9);\n    char *p8 = self + 0x%s;\n    inita4%s(p8);\n'
            '    *(int *)self = (int)vt0%s;\n    *(int *)(self + 4) = (int)vt0%s + 92;\n    *(int *)p9 = (int)vt0%s + 112;\n    *(int *)p8 = (int)vt1%s;\n    *(int *)(self + 124 + 56) = 0;\n    CHBTrace trace(&trace%s);\n    trace.info(msg%s, name%s(self));\n}\n\n') % (
        nm, d(info), nm, s1, nm, s2, nm, msg, nm, d(v0), nm, d(v1),
        nm, base, nm, f1, nm, f2, nm, name,
        nm, a,
        nm, nm, k.group(1), nm, nm, o[0], nm, o[1], nm, nm, nm, nm, nm, nm, nm, nm)
    open("out/g65_try.cc", "w").write(HEAD + body)
    if clscheck.check("out/g65_try.cc", None, False):
        good.append(body)
    else:
        print("FAIL", a)
open(out, "w").write(HEAD + "".join(good))
print(len(good), "of", n)
