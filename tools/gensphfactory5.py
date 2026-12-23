import os
import re, sys
sys.path.insert(0, "tools")
import clscheck
from gensphsetter import dis

HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
out = sys.argv[1]
good = []
syms = []
n = 0
A = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
for a in open(sys.argv[2]).read().split():
    t = open(A + "FUN_" + a + ".S").read()
    if t.count("\t.short") != 33:
        continue
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)
    if "FUN_0807e738" not in pool:
        continue
    ins = dis(int(a, 16))
    txt = "\n".join(ins)
    m = re.search(r"mov\.w 0x[0-9a-f]+,r4 = ([0-9a-f]+)\n(?:mov\.l 0x[0-9a-f]+,r0 = 807e738|jsr @r0)", txt)
    m2 = re.search(r"mov #(\d+),r4\nmov\.l 0x[0-9a-f]+,r0 = 807e738", txt)
    sz = int(m.group(1), 16) if m else int(m2.group(1)) if m2 else None
    c = re.search(r"mov\.w 0x[0-9a-f]+,r6 = ([0-9a-f]+)\njsr @r1\nmov\.l @r9,r7", txt)
    o = re.search(r"add #(\d+),r5", txt)
    ctor = re.search(r"mov\.l 0x[0-9a-f]+,r1 = ([0-9a-f]+)\nmov r9,r5", txt)
    st = re.search(r"mov\.l @\((\d+),r9\),r1\nmov r10,r4\nmov r8,r5\nmov\.l r1,@\((\d+),r8\)\nmov\.l 0x[0-9a-f]+,r1 = ([0-9a-f]+)\nmov r14,r15", txt)
    if not (sz is not None and c and o and ctor and st):
        continue
    n += 1
    ln = len(a) + 1
    sym = "_ZN%dT%sC1EPKiii=0x%s _ZN%dT%snwEj=0x0807e738" % (ln, a, ctor.group(1).zfill(8), ln, a)
    d = int(st.group(2))
    body = ("struct T%s {\n    T%s(const int *p, int c, int v);\n    void *operator new(unsigned size) throw();\n    char m_0[%d];\n    int m_v;\n    char m_pad[%d];\n};\n\n"
            "struct X%s {\n    int reg(T%s *t) __asm__(\"FUN_%s\");\n};\n\n"
            "int create%s(X%s *a, const int *p) __asm__(\"FUN_%s\");\n\nint create%s(X%s *a, const int *p)\n{\n    T%s *t = new T%s(p + %d, %d, *p);\n    t->m_v = p[%d];\n    return a->reg(t);\n}\n\n") % (
        a, a, d, sz - d - 4, a, a, st.group(3).zfill(8), a, a, a, a, a, a, a, int(o.group(1)) // 4, int(c.group(1), 16), int(st.group(1)) // 4)
    open("out/g33_try.cc", "w").write(HEAD + "/* asmtree-syms: %s */\n\n" % sym + body)
    if clscheck.check("out/g33_try.cc", None, False):
        good.append(body)
        syms.append(sym)
    else:
        print("FAIL", a)
open(out, "w").write(HEAD + "/* asmtree-syms: %s */\n\n" % " ".join(syms) + "".join(good))
print(len(good), "of", n)
