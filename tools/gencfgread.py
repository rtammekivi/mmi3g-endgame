"""Generate single-value configuration readers: `char *f(char *self) { CHBTrace trace(&ti); int v = -1; getv(objA, objB, &v); char *o = look(str); if (o) { set(o, ARG); fin(o); } return self; }` with ARG `v > 0`, `(unsigned char)v` or `v` (45-47 instructions): gencfgread.py <out.cc> <address file or comma list>; keeps functions that match."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = ("/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
        "/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */\n"
        '#include "CHBTrace.h"\n\nvoid getv(const char *a, const char *b, int *out) __asm__("FUN_0807c07c");\n\n')
ARGS = {"gt": "v > 0", "uc": "(unsigned char)v", "plain": "v"}


def sym(p):
    if p.startswith(("d_", "s_", "FUN_")):
        return p
    return "d_0" + p[3:]


items = []
for a in addrs:
    try:
        t = open(D + "FUN_%s.S" % a).read()
    except OSError:
        continue
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", x) for x in t.split("\n") if x.startswith("\t.short")]
    if len(pool) != 10 or pool[0] != "FUN_08079758" or pool[2] != "FUN_0807c07c" or pool[9] != "FUN_0807970c":
        continue
    if not 44 <= len(ins) <= 48:
        continue
    kind = "gt" if "cmp/pl r1" in ins else "uc" if "extu.b r5,r5" in ins else "plain"
    ti, oa, ob, look, st, st2, fin = sym(pool[1]), sym(pool[3]), sym(pool[4]), pool[5], pool[6], pool[7], pool[8]
    if not st.startswith(("s_", "0x")):
        continue
    if st.startswith("0x"):
        st = "s_" + st[2:]
    if look.startswith("0x"):
        look = "FUN_" + look[2:]
    b = ('extern const CHBTraceInfo ti%s __asm__("%s");\nextern char oa%s[] __asm__("%s");\nextern char ob%s[] __asm__("%s");\n'
         'extern const char str%s[] __asm__("%s");\nchar *look%s(const char *s) __asm__("%s");\nvoid set%s(char *o, int x) __asm__("%s");\n'
         'void fin%s(char *o) __asm__("%s");\nchar *f%s(char *self) __asm__("FUN_%s");\n\n'
         'char *f%s(char *self)\n{\n    CHBTrace trace(&ti%s);\n    int v = -1;\n    getv(oa%s, ob%s, &v);\n    char *o = look%s(str%s);\n'
         '    if (o) {\n        set%s(o, %s);\n        fin%s(o);\n    }\n    return self;\n}\n\n') % (
        a, ti, a, oa, a, ob, a, st, a, look, a, st2, a, fin, a, a, a, a, a, a, a, a, a, ARGS[kind], a)
    items.append((a, b))
open(out, "w").write(HEAD + "".join(b for _, b in items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(out, None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
good = [b for a, b in items if a not in bad]
open(out, "w").write(HEAD + "".join(good))
print("matched", len(good), "of", len(items), sorted(bad))
