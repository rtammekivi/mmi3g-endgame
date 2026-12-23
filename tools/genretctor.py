"""Generate `R f() { return R(data); }` functions (struct return through r2, constructor taking one data address): genretctor.py <out.cc> <lo-hi,lo-hi,...>; skips addresses already named in src/ and keeps functions that match."""
import glob, os, re, subprocess, sys
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */\n")
ranges = [tuple(int(x, 16) for x in r.split("-")) for r in sys.argv[2].split(",")]
have = set(subprocess.run("grep -rhoE '0[0-9a-f]{7}' src layout/MMI3GApplication.hnav.cobjects", shell=True, capture_output=True,
                          text=True).stdout.split())
SHAPE = ["mov.l r8,@-r15", "mov r2,r4", "mov.l r14,@-r15", "mov r2,r8", "mov.l L,r1", "sts.l pr,@-r15", "mov.l L,r5", "jsr @r1",
         "mov r15,r14", "mov r8,r0", "mov r14,r15", "lds.l @r15+,pr", "mov.l @r15+,r14", "rts", "mov.l @r15+,r8"]


def cand(path, a):
    t = open(path).read()
    ins = []
    for l in t.split("\n"):
        if l.startswith("\t.short"):
            s = re.sub(r"^.*?! [0-9a-f]{8} ", "", l)
            s = re.sub(r"0x[0-9a-f]+", "L", s.split(" !")[0]).strip()
            ins.append(s)
    if ins != SHAPE:
        return None
    pool = re.findall(r"\.(?:u)?a?long (\S+)\t", t)[:2]
    if len(pool) != 2 or not pool[0].startswith("FUN_"):
        return None
    arg = pool[1]
    if arg.startswith("0x"):
        arg = "d_%08x" % int(arg, 16)
    ctor = int(pool[0][4:], 16)
    return ctor, arg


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
syms = " ".join("_ZN9R%sC1EPKv=0x%08x" % (a, c[0]) for a, c in items)
body = "/* asmtree-syms: %s */\n" % syms
for a, (ctor, arg) in items:
    body += ('\nstruct R%s {\n    R%s(const void *);\n    ~R%s();\n    int m_;\n};\n\n'
             'extern const char arg%s[] __asm__("%s");\n'
             'R%s make%s() __asm__("FUN_%s");\n\n'
             'R%s make%s()\n{\n    return R%s(arg%s);\n}\n') % (a, a, a, a, arg, a, a, a, a, a, a, a)
open("out/t/rc_all.cc", "w").write(HEAD + body)
import io, contextlib
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/t/rc_all.cc", None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
good = [x for x in items if x[0] not in bad]
syms = " ".join("_ZN9R%sC1EPKv=0x%08x" % (a, c[0]) for a, c in good)
body = "/* asmtree-syms: %s */\n" % syms
for a, (ctor, arg) in good:
    body += ('\nstruct R%s {\n    R%s(const void *);\n    ~R%s();\n    int m_;\n};\n\n'
             'extern const char arg%s[] __asm__("%s");\n'
             'R%s make%s() __asm__("FUN_%s");\n\n'
             'R%s make%s()\n{\n    return R%s(arg%s);\n}\n') % (a, a, a, a, arg, a, a, a, a, a, a, a)
open(sys.argv[1], "w").write(HEAD + body)
print("matched", len(good), "of", len(items), sorted(bad)[:10])
