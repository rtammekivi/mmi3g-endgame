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
    if t.count("\t.short") != 26:
        continue
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)
    if "FUN_0807e738" not in pool or len(pool) < 3:
        continue
    ins = dis(int(a, 16))
    txt = "\n".join(ins)
    m = re.search(r"mov\.w 0x[0-9a-f]+,r4 = ([0-9a-f]+)\njsr @r0", txt)
    m2 = re.search(r"mov #(\d+),r4\nmov\.l r9,@-r15", txt)
    sz = int(m.group(1), 16) if m else int(m2.group(1)) if m2 else None
    c = re.search(r"mov\.w 0x[0-9a-f]+,r6 = ([0-9a-f]+)\njsr @r1\nmov\.l @r9,r7", txt)
    o = re.search(r"add #(\d+),r5", txt)
    ctor = re.search(r"mov\.l 0x[0-9a-f]+,r1 = ([0-9a-f]+)\nmov r9,r5", txt)
    if not (sz is not None and c and o and ctor):
        continue
    n += 1
    ln = len(a) + 1
    sym = "_ZN%dT%sC1EPKiii=0x%s _ZN%dT%snwEj=0x0807e738" % (ln, a, ctor.group(1).zfill(8), ln, a)
    body = ("struct T%s {\n    T%s(const int *p, int c, int v);\n    void *operator new(unsigned size) throw();\n    char m_[%d];\n};\n\n"
            "T%s *create%s(void *x, const int *p) __asm__(\"FUN_%s\");\n\nT%s *create%s(void *x, const int *p)\n{\n    return new T%s(p + %d, %d, *p);\n}\n\n") % (
        a, a, sz, a, a, a, a, a, a, int(o.group(1)) // 4, int(c.group(1), 16))
    open("out/g26_try.cc", "w").write(HEAD + "/* asmtree-syms: %s */\n\n" % sym + body)
    if clscheck.check("out/g26_try.cc", None, False):
        good.append(body)
        syms.append(sym)
    else:
        print("FAIL", a)
open(out, "w").write(HEAD + "/* asmtree-syms: %s */\n\n" % " ".join(syms) + "".join(good))
print(len(good), "of", n)
