"""Generate `void set(self, v) { self->field = v; notify(self, mask); }` and the `const int *` variant (11-12 instructions, notify a sibling call): gensetnotify.py <out.cc> <lo-hi,...>; skips addresses already named in src/ and keeps functions that match."""
import glob, io, contextlib, os, re, subprocess, sys
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */\n"
ranges = [tuple(int(x, 16) for x in r.split("-")) for r in sys.argv[2].split(",")]
have = set(subprocess.run("grep -rhoE '0[0-9a-f]{7}' src layout/MMI3GApplication.hnav.cobjects", shell=True, capture_output=True,
                          text=True).stdout.split())
S1 = ["mov.l r14,@-r15", "mov.w L,r0", "sts.l pr,@-r15", "mov.l r5,@(r0,r4)", "mov r15,r14", "mov.l L,r5", "mov.l L,r1", "mov r14,r15",
      "lds.l @r15+,pr", "jmp @r1", "mov.l @r15+,r14"]
S2 = ["mov.l r14,@-r15", "sts.l pr,@-r15", "mov.w L,r0", "mov r15,r14", "mov.l @r5,r1", "mov.l L,r5", "mov.l r1,@(r0,r4)", "mov.l L,r1",
      "mov r14,r15", "lds.l @r15+,pr", "jmp @r1", "mov.l @r15+,r14"]


def cand(path, a):
    t = open(path).read()
    ins = []
    raw = []
    for l in t.split("\n"):
        if l.startswith("\t.short"):
            s = re.sub(r"^.*?! [0-9a-f]{8} ", "", l)
            raw.append(s)
            ins.append(s.split(" !")[0].strip())
    norm = [re.sub(r"0x[0-9a-f]+", "L", x) for x in ins]
    pool = re.findall(r"\.(?:u)?a?long (\S+)\t", t)
    if norm == S1:
        kind, wi, mi = "val", 1, 5
    elif norm == S2:
        kind, wi, mi = "ptr", 2, 5
    else:
        return None
    off = int(re.search(r"! ([0-9a-f]+)$", raw[wi]).group(1), 16)
    mask = int(re.search(r"! ([0-9a-f]+)$", raw[mi]).group(1), 16)
    callee = [p for p in pool if p.startswith("FUN_")]
    if len(callee) != 1:
        return None
    return kind, off, mask, callee[0]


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
    for a, (kind, off, mask, callee) in its:
        body += '\nvoid notify%s(char *self, unsigned mask) __asm__("%s");\nvoid set%s(char *self, %s v) __asm__("FUN_%s");\n\n' % (
            a, callee, a, "int" if kind == "val" else "const int *", a)
        body += 'void set%s(char *self, %s v)\n{\n    *(int *)(self + %d) = %sv;\n    notify%s(self, 0x%x);\n}\n' % (
            a, "int" if kind == "val" else "const int *", off, "" if kind == "val" else "*", a, mask)
    return body


open("out/t/sn_all.cc", "w").write(render(items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/t/sn_all.cc", None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
good = [x for x in items if x[0] not in bad]
open(sys.argv[1], "w").write(render(good))
print("matched", len(good), "of", len(items), sorted(bad)[:10])
