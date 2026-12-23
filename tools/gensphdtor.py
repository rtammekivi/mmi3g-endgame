import os
import re, sys
sys.path.insert(0, "tools")
import clscheck
from gensphsetter import dis

FL = "-gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb"
A = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
res = {32: [], 34: []}
for a in open(sys.argv[2]).read().split():
    t = open(A + "FUN_" + a + ".S").read()
    k = t.count("\t.short")
    if k not in (32, 34):
        continue
    ins = dis(int(a, 16))
    txt = "\n".join(ins)
    if not txt.startswith("mov.l r8,@-r15\nmov.l r9,@-r15\nmov r4,r9\nmov.l r14,@-r15\nmov.l 0x"):
        continue
    v = re.findall(r"mov\.l 0x[0-9a-f]+,r1 = ([0-9a-f]+)", txt)
    o = re.findall(r"mov\.w 0x[0-9a-f]+,r\d+ = ([0-9a-f]+)", txt)
    if len(o) != 2 or "add #92,r1" not in txt:
        continue
    want = 6 if k == 34 else 5
    if len(v) != want:
        continue
    vt0, vt1, fa, fb, fc = v[0], v[1], v[2], v[3], v[4]
    n_ = a
    body = ('extern char vt0%s[] __asm__("d_0%s");\nextern char vt1%s[] __asm__("d_0%s");\n\nvoid finia4%s(char *p) __asm__("FUN_0%s");\nvoid fini94%s(char *p) __asm__("FUN_0%s");\nvoid fbase%s(char *self) __asm__("FUN_0%s");\n'
            'void dtor%s(char *self) __asm__("FUN_%s");\n\nvoid dtor%s(char *self)\n{\n    *(int *)self = (int)vt0%s;\n    *(int *)(self + 4) = (int)vt0%s + 92;\n    char *p9 = self + 0x%s;\n    *(int *)p9 = (int)vt0%s + 112;\n    char *p8 = self + 0x%s;\n    *(int *)p8 = (int)vt1%s;\n    finia4%s(p8);\n    fini94%s(p9);\n    fbase%s(self);\n%s}\n\n') % (
        n_, vt0.lstrip("0"), n_, vt1.lstrip("0"), n_, fa.lstrip("0"), n_, fb.lstrip("0"), n_, fc.lstrip("0"),
        n_, a, n_, n_, n_, o[0], n_, o[1], n_, n_, n_, n_, ("    del%s(self);\n" % n_) if k == 34 else "")
    if k == 34:
        body = body.replace("void dtor%s(char *self) __asm__" % n_, 'void del%s(char *self) __asm__("FUN_0807e414");\nvoid dtor%s(char *self) __asm__' % (n_, n_), 1)
    hdr = "/* cflags: %s%s */\n\n" % (FL, " -fno-optimize-sibling-calls" if k == 32 else "")
    open("out/g3234_try.cc", "w").write(hdr + body)
    if clscheck.check("out/g3234_try.cc", None, False):
        res[k].append(body)
    else:
        print("FAIL", a, k)
for k, nm in ((32, "out/AV6_g32.cc"), (34, "out/AV6_g34d.cc")):
    hdr = "/* cflags: %s%s */\n\n" % (FL, " -fno-optimize-sibling-calls" if k == 32 else "")
    open(nm, "w").write(hdr + "".join(res[k]))
    print(k, len(res[k]))
