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
    if t.count("\t.short") != 13:
        continue
    ins = dis(int(a, 16))
    txt = "\n".join(ins)
    if not txt.startswith("mov.l r14,@-r15\nmov r4,r2\nsts.l pr,@-r15\nmov.l @r5,r1\nadd #"):
        continue
    b = re.search(r"add #(\d+),r2", txt)
    d = re.search(r"mov\.l r1,@\((\d+),r2\)", txt)
    i = re.search(r"mov\.l 0x[0-9a-f]+,r5 = ([0-9a-f]+)", txt)
    f = re.search(r"mov\.l 0x[0-9a-f]+,r1 = ([0-9a-f]+)\nmov r14,r15", txt)
    if not (b and d and i and f):
        continue
    n += 1
    body = ("struct S%s {\n    void set(const int &v) __asm__(\"FUN_%s\");\n    void notify(unsigned id) __asm__(\"FUN_%s\");\n    struct Sub { char m_pad[%s]; int m_v; };\n    Sub &sub() { return *(Sub *)((char *)this + %s); }\n};\n\n"
            "void S%s::set(const int &v)\n{\n    sub().m_v = v;\n    notify(0x%s);\n}\n\n") % (a, a, f.group(1).zfill(8), d.group(1), b.group(1), a, i.group(1))
    open("out/g13_try.cc", "w").write(HEAD + body)
    if clscheck.check("out/g13_try.cc", None, False):
        good.append(body)
    else:
        print("FAIL", a)
open(out, "w").write(HEAD + "".join(good))
print(len(good), "of", n)
