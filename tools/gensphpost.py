import os
import re, sys
sys.path.insert(0, "tools")
import clscheck
from gensphsetter import dis

HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n\n"
out = sys.argv[1]
good = []
n = 0
A = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
for a in open(sys.argv[2]).read().split():
    t = open(A + "FUN_" + a + ".S").read()
    if t.count("\t.short") != 41:
        continue
    ins = dis(int(a, 16))
    txt = "\n".join(ins)
    m = re.search(r"mov\.l 0x[0-9a-f]+,r0 = ([0-9a-f]+)\nsts\.l pr,@-r15\njsr @r0\nmov r15,r14\ntst r0,r0\nbt\.s 0x[0-9a-f]+\nmov r8,r4\nmov\.l 0x[0-9a-f]+,r1 = ([0-9a-f]+)\nmov\.l r10,@\((\d+),r9\)\njsr @r1\nmov r9,r5\nbra 0x[0-9a-f]+\nmov r12,r0\nmov\.l 0x[0-9a-f]+,r1 = ([0-9a-f]+)\nmov r9,r5\nmov r10,r6\nmov r11,r7\njsr @r1\nmov #1,r12", txt)
    if not m:
        continue
    n += 1
    body = ("struct M%s {\n    char m_0[%s];\n    int m_v;\n};\n\nstruct Q%s {\n    int f(M%s *m, int a, int b) __asm__(\"FUN_%s\");\n    int test(int a) __asm__(\"FUN_%s\");\n    void ok(M%s *m) __asm__(\"FUN_%s\");\n    void fail(M%s *m, int b, int a) __asm__(\"FUN_%s\");\n};\n\n"
            "int Q%s::f(M%s *m, int a, int b)\n{\n    int r = 0;\n    if (test(a)) {\n        m->m_v = b;\n        ok(m);\n    } else {\n        fail(m, b, a);\n        r = 1;\n    }\n    return r;\n}\n\n") % (
        a, m.group(3), a, a, a, m.group(1).zfill(8), a, m.group(2).zfill(8), a, m.group(4).zfill(8), a, a)
    open("out/g41_try.cc", "w").write(HEAD + body)
    if clscheck.check("out/g41_try.cc", None, False):
        good.append(body)
    else:
        print("FAIL", a)
open(out, "w").write(HEAD + "".join(good))
print(len(good), "of", n)
