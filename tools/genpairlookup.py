"""Generate frame-pointer wrappers `int f(char *self, const int &k) { int z = 0; R r(k, z); return g(self, &r); }` (8-byte pair with a destructor): genpairlookup.py <out.cc>; keeps functions that match. Run from the repo root in nix develop."""
import contextlib
import glob
import io
import os
import re
import sys

sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else None
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing "
        "-fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */\n")
items = []
for f in sorted(glob.glob(D + "FUN_*.S")):
    a = os.path.basename(f)[4:12]
    if GEN_ONLY is not None and a not in GEN_ONLY:
        continue
    t = open(f).read()
    if "@function" not in t:
        continue
    full = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if len(full) != 28:
        continue
    pools = re.findall(r"mov\.l 0x[0-9a-f]+,r\d+ ! ([0-9a-f]+)", " \n".join(full))
    norm = [re.sub(r"0x[0-9a-f]+,(r\d+) ! [0-9a-f]+", r"X,\1", x) for x in full]
    ref = ["mov.l r8,@-r15", "mov #0,r1", "mov.l r14,@-r15", "mov r4,r8", "sts.l pr,@-r15", "add #-12,r15", "mov r15,r14",
           "mov.l r1,@(8,r14)", "mov.l X,r1", "mov r14,r4", "mov r14,r6", "jsr @r1", "add #8,r6", "mov.l X,r0", "mov r14,r5",
           "jsr @r0", "mov r8,r4", "mov.l X,r1", "mov r0,r8", "jsr @r1", "mov r14,r4", "add #12,r14", "mov r8,r0", "mov r14,r15",
           "lds.l @r15+,pr", "mov.l @r15+,r14", "rts", "mov.l @r15+,r8"]
    if norm != ref or len(pools) != 3:
        continue
    items.append((a, pools))


def build(its, path):
    syms = []
    body = ""
    for a, p in its:
        syms.append("_ZN9R%sC1ERKiS1_=0x%s" % (a, p[0]))
        syms.append("_ZN9R%sD1Ev=0x%s" % (a, p[2]))
        body += ("struct R%s {\n    char m[8];\n    R%s(const int &, const int &);\n    ~R%s();\n};\n"
                 "int g%s(char *, R%s *) __asm__(\"FUN_0%s\");\nint f%s(char *self, const int &k) __asm__(\"FUN_%s\");\n"
                 "int f%s(char *self, const int &k)\n{\n    int z = 0;\n    R%s r(k, z);\n    return g%s(self, &r);\n}\n\n") % (
                     a, a, a, a, a, p[1], a, a, a, a, a)
    open(path, "w").write(HEAD + "/* asmtree-syms: %s */\n" % " ".join(syms) + body)


build(items, "out/pl_try.cc")
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/pl_try.cc", None, True)
out = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
if "rror" in out and not bad:
    print(out[:1500])
    sys.exit(1)
good = [i for i in items if i[0] not in bad]
print("tried", len(items), "ok", len(good), "bad", sorted(bad))
build(good, sys.argv[1])
