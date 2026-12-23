"""Generate `void d(char *self) { *(int *)self = vtable; *(int *)(self + N) = 0; base(self); }` (13 instructions, base call not a sibling call): genvdtor.py <out.cc> <lo-hi,lo-hi,...>; skips addresses already named in src/ and keeps functions that match."""
import glob, io, contextlib, os, re, subprocess, sys
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */\n")
ranges = [tuple(int(x, 16) for x in r.split("-")) for r in sys.argv[2].split(",")]
have = set(subprocess.run("grep -rhoE '0[0-9a-f]{7}' src layout/MMI3GApplication.hnav.cobjects", shell=True, capture_output=True,
                          text=True).stdout.split())


def cand(path, a):
    t = open(path).read()
    ins = []
    for l in t.split("\n"):
        if l.startswith("\t.short"):
            s = re.sub(r"^.*?! [0-9a-f]{8} ", "", l)
            ins.append(s.split(" !")[0].strip())
    if len(ins) != 13:
        return None
    pat = [r"mov\.l 0x[0-9a-f]+,r1", r"mov\.l r14,@-r15", r"mov\.l r1,@r4", r"mov #0,r1", r"mov\.l r1,@\((\d+),r4\)",
           r"mov\.l 0x[0-9a-f]+,r1", r"sts\.l pr,@-r15", r"jsr @r1", r"mov r15,r14", r"mov r14,r15", r"lds\.l @r15\+,pr", r"rts",
           r"mov\.l @r15\+,r14"]
    m = None
    for i, p in enumerate(pat):
        mm = re.fullmatch(p, ins[i])
        if not mm:
            return None
        if i == 4:
            m = mm
    pool = re.findall(r"\.(?:u)?a?long (\S+)\t", t)[:2]
    if len(pool) != 2 or not pool[1].startswith("FUN_"):
        return None
    vt = pool[0]
    if vt.startswith("0x"):
        vt = "d_%08x" % int(vt, 16)
    return vt, int(m.group(1)), pool[1]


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
    body = ""
    for a, (vt, off, base) in its:
        body += ('\nextern char vt%s[] __asm__("%s");\n'
                 'void fbase%s(char *self) __asm__("%s");\n'
                 'void dtor%s(char *self) __asm__("FUN_%s");\n\n'
                 'void dtor%s(char *self)\n{\n    *(int *)self = (int)vt%s;\n    *(int *)(self + %d) = 0;\n    fbase%s(self);\n}\n'
                 ) % (a, vt, a, base, a, a, a, a, off, a)
    return HEAD + body


open("out/t/vd_all.cc", "w").write(render(items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/t/vd_all.cc", None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
good = [x for x in items if x[0] not in bad]
open(sys.argv[1], "w").write(render(good))
print("matched", len(good), "of", len(items), sorted(bad)[:10])
