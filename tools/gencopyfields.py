"""Generate field-by-field copy functions `S *f(S *a, const S *b) { a->m_0 = b->m_0; ...; return a; }` (or void) for functions made only of
`mov.l/w/b @(k,r5),r1; mov.l/w/b r1,@(k,r4)` pairs: gencopyfields.py <out.cc> <address file or comma list>; keeps functions that match."""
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
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n\n"
TY = {"l": "int", "w": "short", "b": "char"}
FRAME = ("mov.l r14,@-r15", "sts.l pr,@-r15", "mov r15,r14", "mov r14,r15", "lds.l @r15+,pr", "rts", "mov.l @r15+,r14")


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", x) for x in t.split("\n") if x.startswith("\t.short")]
    ret = False
    pairs = []
    pend = None
    for i in ins:
        if i in FRAME:
            continue
        if i == "mov r4,r0":
            ret = True
            continue
        m = re.match(r"mov\.([lwb]) @(?:r5|\((\d+),r5\)),r1$", i)
        if m and pend is None:
            pend = (m.group(1), int(m.group(2) or 0))
            continue
        m = re.match(r"mov\.([lwb]) r1,@(?:r4|\((\d+),r4\))$", i)
        if m and pend and pend[0] == m.group(1) and pend[1] == int(m.group(2) or 0):
            pairs.append(pend)
            pend = None
            continue
        return None
    if pend or not pairs:
        return None
    return ret, pairs


def render(a, ret, pairs):
    size = max(k + {"l": 4, "w": 2, "b": 1}[s] for s, k in pairs)
    fields = "".join("    %s m_%d;\n" % (TY[s], k) for s, k in sorted(pairs, key=lambda p: p[1]))
    body = "".join("    a->m_%d = b->m_%d;\n" % (k, k) for s, k in pairs)
    rt = "S%s *" % a if ret else "void "
    return ("struct S%s {\n%s};\n%sf%s(S%s *a, const S%s *b) __asm__(\"FUN_%s\");\n\n%sf%s(S%s *a, const S%s *b)\n{\n%s%s}\n\n"
            % (a, fields, rt, a, a, a, a, rt, a, a, a, body, "    return a;\n" if ret else ""))


items = []
for a in addrs:
    try:
        p = parse(a)
    except OSError:
        continue
    if p:
        items.append((a, render(a, *p)))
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
