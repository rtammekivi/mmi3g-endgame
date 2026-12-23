"""Generate hb/condCallAll.cc: `R f(char *self) { R p = A(self + o1); if (p) B(self + o2, K); return p; }` (offsets through mov.w constants). Keeps only functions that match. Run in nix develop: gencondcall.py <out.cc>"""
import glob, os, re, sys
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */\n\n"
SHAPE = ("mov.l r8,@-r15; mov.l r9,@-r15; mov r4,r9; mov.l r14,@-r15; mov.l A,r0; sts.l pr,@-r15; mov.w A,r1; mov r15,r14; jsr @r0; add r1,r4; "
         "tst r0,r0; bt.s A; mov r0,r8; mov.w A,r1; mov r9,r4; add r1,r4; mov.l A,r1; jsr @r1; mov #N,r5; mov r8,r0; mov r14,r15; "
         "lds.l @r15+,pr; mov.l @r15+,r14; mov.l @r15+,r9; rts; mov.l @r15+,r8")


def cand(path, a):
    t = open(path).read()
    ins = []
    for l in t.split("\n"):
        if l.startswith("\t.short"):
            m = re.search(r"! [0-9a-f]{8} (.*)$", l)
            ins.append(re.sub(r"\s+", " ", m.group(1)).strip())
    norm = [re.sub(r"0x[0-9a-f]+", "A", re.sub(r"#-?\d+", "#N", re.sub(r" ! [0-9a-f]+$", "", x))) for x in ins]
    if "; ".join(norm) != SHAPE:
        return None
    pool = [x for x in re.findall(r"\.(?:u)?a?long (\S+)\t", t) if x.startswith("FUN_")]
    if len(pool) != 2:
        return None
    ws = [int(re.search(r"! ([0-9a-f]+)$", x).group(1), 16) for x in ins if x.startswith("mov.w ")]
    k = int(re.search(r"mov #(-?\d+),r5", " ".join(ins)).group(1))
    return pool, ws, k


items = []
for f in sorted(glob.glob(d + "FUN_*.S")):
    a = os.path.basename(f)[4:12]
    try:
        c = cand(f, a)
    except Exception:
        c = None
    if not c:
        continue
    (A, B), (o1, o2), k = c
    b = ("int a%s(char *p) __asm__(\"%s\");\nvoid b%s(char *p, int k) __asm__(\"%s\");\nint f%s(char *self) __asm__(\"FUN_%s\");\n\n"
         "int f%s(char *self)\n{\n    int p = a%s(self + %d);\n    if (p)\n        b%s(self + %d, %d);\n    return p;\n}\n"
         % (a, A, a, B, a, a, a, a, o1, a, o2, k))
    items.append((a, b))
print(len(items), "candidates")
good = []
for a, t in items:
    open("out/cc_try.cc", "w").write(HEAD + t)
    if clscheck.check("out/cc_try.cc", None, False):
        good.append(t)
open(sys.argv[1], "w").write(HEAD + "\n".join(good))
print(len(good), "of", len(items))
