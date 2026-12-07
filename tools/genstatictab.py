"""Generate the lazily filled 8-word tables `T *get() { if (flag == 0) { pa = A; pb = B; t.v0..v4 = n; t.p = A; t.q = B; t.z = 0; flag = 1; } return &t; }` (34 instructions): genstatictab.py <out.cc> <lo-hi,...>; skips addresses already named in src/ and keeps functions that match."""
import glob, io, contextlib, os, re, subprocess, sys
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build/MMI3GApplication/asm/seg0/")
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */\n\nstruct Tab {\n    int v0, v1, v2, v3, v4, z;\n    const char *p;\n    const char *q;\n};\n"
ranges = [tuple(int(x, 16) for x in r.split("-")) for r in sys.argv[2].split(",")]
have = set(subprocess.run("grep -rhoE '0[0-9a-f]{7}' src layout/MMI3GApplication.cobjects", shell=True, capture_output=True,
                          text=True).stdout.split())
SHAPE = ["mov.l r14,@-r15", "sts.l pr,@-r15", "mov.l L,r5", "mov.l @r5,r6", "tst r6,r6", "bf.s L", "mov r15,r14", "mov.l L,r7",
         "mov #N,r2", "mov.l L,r1", "mov.l L,r3", "mov.l r7,@r1", "mov.l L,r1", "mov.l r3,@r1", "mov.l L,r1", "mov.l r2,@r1",
         "mov #N,r2", "mov.l r2,@(4,r1)", "mov #N,r2", "mov.l r2,@(8,r1)", "mov #N,r2", "mov.l r7,@(24,r1)", "mov.l r2,@(12,r1)",
         "mov #N,r2", "mov.l r3,@(28,r1)", "mov.l r2,@(16,r1)", "mov.l r6,@(20,r1)", "mov #N,r1", "mov.l r1,@r5", "mov.l L,r0",
         "mov r14,r15", "lds.l @r15+,pr", "rts", "mov.l @r15+,r14"]


def cand(path, a):
    t = open(path).read()
    ins = []
    for l in t.split("\n"):
        if l.startswith("\t.short"):
            s = re.sub(r"^.*?! [0-9a-f]{8} ", "", l)
            ins.append(s.split(" !")[0].strip())
    norm = [re.sub(r"0x[0-9a-f]+", "L", re.sub(r"#-?\d+,", "#N,", x)) for x in ins]
    if norm != SHAPE:
        return None
    nums = [int(re.match(r"mov #(-?\d+),r2", ins[i]).group(1)) for i in (8, 16, 18, 20, 23)]
    pool = re.findall(r"\.(?:u)?a?long (\S+)\t", t)[:6]
    pool = [("d_%08x" % int(x, 16)) if x.startswith("0x") else x for x in pool]
    if len(pool) != 6:
        return None
    return nums, pool


items = []
for f in sorted(glob.glob(d + "FUN_*.S")):
    a = os.path.basename(f)[4:12]
    if not any(lo <= int(a, 16) < hi for lo, hi in ranges) or a in have:
        continue
    try:
        c = cand(f, a)
    except Exception:
        c = None
    if c:
        items.append((a, c))
print(len(items), "candidates")


def render(its):
    body = HEAD
    for a, (nums, pool) in its:
        flag, sa, pa, sb, pb, tab = pool
        body += ('\nextern int flag%s __asm__("%s");\nextern const char *ptrA%s __asm__("%s");\nextern const char *ptrB%s __asm__("%s");\n'
                 'extern Tab tab%s __asm__("%s");\nextern const char strA%s[] __asm__("%s");\nextern const char strB%s[] __asm__("%s");\n\n'
                 'Tab *get%s() __asm__("FUN_%s");\n\nTab *get%s()\n{\n    if (flag%s == 0) {\n        ptrA%s = strA%s;\n        ptrB%s = strB%s;\n'
                 '        tab%s.v0 = %d;\n        tab%s.v1 = %d;\n        tab%s.v2 = %d;\n        tab%s.v3 = %d;\n        tab%s.v4 = %d;\n'
                 '        tab%s.p = strA%s;\n        tab%s.q = strB%s;\n        tab%s.z = 0;\n        flag%s = 1;\n    }\n    return &tab%s;\n}\n'
                 ) % (a, flag, a, pa, a, pb, a, tab, a, sa, a, sb, a, a, a, a, a, a, a, a, a, nums[0], a, nums[1], a, nums[2], a, nums[3],
                      a, nums[4], a, a, a, a, a, a, a)
    return body


open("out/t/st_all.cc", "w").write(render(items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/t/st_all.cc", None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
good = [x for x in items if x[0] not in bad]
open(sys.argv[1], "w").write(render(good))
print("matched", len(good), "of", len(items), sorted(bad)[:10])
