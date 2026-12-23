import os
import re, sys
sys.path.insert(0, "tools")
import clscheck
from gensphsetter import dis

HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */\n\n"
out = sys.argv[1]
good = []
n = 0
A = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
for a in open(sys.argv[2]).read().split():
    t = open(A + "FUN_" + a + ".S").read()
    if t.count("\t.short") != 8:
        continue
    ins = dis(int(a, 16))
    txt = "\n".join(ins)
    if not txt.startswith("mov.l r14,@-r15\nsts.l pr,@-r15"):
        continue
    m = re.search(r"mov\.w 0x[0-9a-f]+,r0 = ([0-9a-f]+)", txt) or re.search(r"mov #(-?\d+),r0", txt)
    if not m:
        continue
    v = int(m.group(1), 16) if "mov.w" in m.group(0) else int(m.group(1))
    if v >= 32768:
        v -= 65536
    n += 1
    body = "struct S%s {\n    int f() __asm__(\"FUN_%s\");\n};\n\nint S%s::f()\n{\n    return %d;\n}\n\n" % (a, a, a, v)
    open("out/g8_try.cc", "w").write(HEAD + body)
    if clscheck.check("out/g8_try.cc", None, False):
        good.append(body)
    else:
        print("FAIL", a, txt.replace("\n", ";"))
open(out, "w").write(HEAD + "".join(good))
print(len(good), "of", n)
