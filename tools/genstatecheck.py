"""Generate `void f(Obj *self, const void *a) { if (state == 2 && check(sub)) return; set(sub, a); notify(self, mask); }` (37 instructions, state read at a fixed offset behind a base): genstatecheck.py <out.cc> <lo-hi,...>; skips addresses already named in src/ and keeps functions that match."""
import glob, io, contextlib, os, re, subprocess, sys
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */\n\nstruct Inner {\n    int m_[64];\n};\n"
ranges = [tuple(int(x, 16) for x in r.split("-")) for r in sys.argv[2].split(",")]
have = set(subprocess.run("grep -rhoE '0[0-9a-f]{7}' src layout/MMI3GApplication.hnav.cobjects", shell=True, capture_output=True,
                          text=True).stdout.split())
SHAPE = ["mov.l r8,@-r15", "mov r4,r1", "mov.l r9,@-r15", "add #N,r1", "mov.l r14,@-r15", "mov r4,r8", "sts.l pr,@-r15",
         "mov.l @(N,r1),r0", "mov r15,r14", "cmp/eq #N,r0", "bf.s L", "mov r5,r9", "mov.l L,r0", "jsr @r0", "add #N,r4", "tst r0,r0",
         "bf L", "mov.l L,r0", "mov r9,r5", "mov r8,r4", "jsr @r0", "add #N,r4", "mov.l L,r5", "mov r8,r4", "mov.l L,r1",
         "mov r14,r15", "lds.l @r15+,pr", "mov.l @r15+,r14", "mov.l @r15+,r9", "jmp @r1", "mov.l @r15+,r8", "mov r14,r15",
         "lds.l @r15+,pr", "mov.l @r15+,r14", "mov.l @r15+,r9", "rts", "mov.l @r15+,r8"]


SHAPE2 = ["mov.l r8,@-r15", "mov r4,r8", "mov.l r9,@-r15", "mov r5,r9", "mov.l r14,@-r15", "sts.l pr,@-r15", "mov.w L,r0",
          "mov.l @(r0,r4),r0", "cmp/eq #N,r0", "bf.s L", "mov r15,r14", "mov.l L,r0", "mov.w L,r1", "jsr @r0", "add r1,r4", "tst r0,r0",
          "bf L", "mov.l L,r0", "mov r9,r5", "mov.w L,r1", "mov r8,r4", "jsr @r0", "add r1,r4", "mov.l L,r5", "mov r8,r4", "mov.l L,r1",
          "mov r14,r15", "lds.l @r15+,pr", "mov.l @r15+,r14", "mov.l @r15+,r9", "jmp @r1", "mov.l @r15+,r8", "mov r14,r15",
          "lds.l @r15+,pr", "mov.l @r15+,r14", "mov.l @r15+,r9", "rts", "mov.l @r15+,r8"]


def cand(path, a):
    t = open(path).read()
    ins = []
    raw = []
    for l in t.split("\n"):
        if l.startswith("\t.short"):
            s = re.sub(r"^.*?! [0-9a-f]{8} ", "", l)
            raw.append(s)
            ins.append(s.split(" !")[0].strip())
    norm = [re.sub(r"0x[0-9a-f]+", "L", re.sub(r"#-?\d+", "#N", re.sub(r"\(\d+,", "(N,", x))) for x in ins]
    if norm == SHAPE2:
        st = int(re.search(r"! ([0-9a-f]+)$", raw[6]).group(1), 16)
        sub = int(re.search(r"! ([0-9a-f]+)$", raw[12]).group(1), 16)
        state = int(re.fullmatch(r"cmp/eq #(-?\d+),r0", ins[8]).group(1))
        pool = re.findall(r"\.(?:u)?a?long (\S+)\t", t)[1:5]
        if len(pool) != 4 or not pool[2].startswith("0x"):
            return None
        return 0, st, state, sub, pool[0], pool[1], int(pool[2], 16), pool[3]
    if norm != SHAPE:
        return None
    base = int(re.fullmatch(r"add #(-?\d+),r1", ins[3]).group(1))
    off = int(re.fullmatch(r"mov\.l @\((\d+),r1\),r0", ins[7]).group(1))
    state = int(re.fullmatch(r"cmp/eq #(-?\d+),r0", ins[9]).group(1))
    sub = int(re.fullmatch(r"add #(-?\d+),r4", ins[14]).group(1))
    pool = re.findall(r"\.(?:u)?a?long (\S+)\t", t)[:4]
    if len(pool) != 4:
        return None
    mask = pool[2]
    mask = int(mask, 16) if mask.startswith("0x") else None
    if mask is None or not pool[0].startswith("FUN_") or not pool[1].startswith("FUN_") or not pool[3].startswith("FUN_"):
        return None
    return base, off, state, sub, pool[0], pool[1], mask, pool[3]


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
    for a, (base, off, state, sub, chk, setf, mask, notif) in its:
        body += ('\nint check%s(char *p) __asm__("%s");\nint set%s(char *p, const void *a) __asm__("%s");\n'
                 'void notify%s(char *self, unsigned mask) __asm__("%s");\nvoid f%s(char *self, const void *a) __asm__("FUN_%s");\n\n'
                 'void f%s(char *self, const void *a)\n{\n    int *state = (int *)(self + %d);\n'
                 '    if (state[%d] == %d && check%s(self + %d))\n        return;\n    set%s(self + %d, a);\n    notify%s(self, 0x%x);\n}\n'
                 ) % (a, chk, a, setf, a, notif, a, a, a, base, off // 4, state, a, sub, a, sub, a, mask)
    return body


open("out/t/sc_all.cc", "w").write(render(items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/t/sc_all.cc", None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
good = [x for x in items if x[0] not in bad]
open(sys.argv[1], "w").write(render(good))
print("matched", len(good), "of", len(items), sorted(bad)[:10])
