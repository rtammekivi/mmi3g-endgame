"""Generate hb/getStringAll.cc: `CHBString get(this) { return m_x; }` getters (struct return through r2, copy constructor called with this+N). Keeps only functions that match. Run in nix develop: gengetstring.py <out.cc>"""
import glob, os, re, sys
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
        "/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 */\n#include \"CHBString.h\"\n\n")
SHAPE = ("mov.l r8,@-r15; mov r4,r5; mov.l r14,@-r15; mov r2,r8; mov.l A,r1; add #N,r5; sts.l pr,@-r15; mov r2,r4; jsr @r1; "
         "mov r15,r14; mov r8,r0; mov r14,r15; lds.l @r15+,pr; mov.l @r15+,r14; rts; mov.l @r15+,r8")
items = []
for f in sorted(glob.glob(d + "FUN_*.S")):
    a = os.path.basename(f)[4:12]
    t = open(f).read()
    if "FUN_08078b38" not in t or "mov r2,r8" not in t:
        continue
    ins = []
    for l in t.split("\n"):
        if l.startswith("\t.short"):
            m = re.search(r"! [0-9a-f]{8} (.*)$", l)
            x = m.group(1).split(" !")[0].strip()
            ins.append(re.sub(r"0x[0-9a-f]+", "A", re.sub(r"#-?\d+", "#N", x)))
    if "; ".join(ins) != SHAPE:
        continue
    n = re.search(r"add #(-?\d+),r5", t).group(1) if False else None
    for l in t.split("\n"):
        m = re.search(r"add #(-?\d+),r5$", l.strip())
        if m:
            n = int(m.group(1))
    items.append((a, "CHBString get%s(char *p) __asm__(\"FUN_%s\");\n\nCHBString get%s(char *p)\n{\n    return *(const CHBString *)(p + %d);\n}\n" % (a, a, a, n)))
print(len(items), "candidates")
good = []
for a, t in items:
    open("out/gs_try.cc", "w").write(HEAD + t)
    if clscheck.check("out/gs_try.cc", None, False):
        good.append(t)
open(sys.argv[1], "w").write(HEAD + "\n".join(good))
print(len(good), "of", len(items))
