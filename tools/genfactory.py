"""Generate the `new T(args)` factory functions (null-checked operator new, then constructor): genfactory.py <out.cc> <lo> <hi> over a hex address range; keeps functions that match."""
import re, sys, os, pickle, subprocess
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
lo, hi = sys.argv[2], sys.argv[3]
s, f = pickle.load(open('out/asmindex.pkl', 'rb'))
txt = subprocess.run("grep -rhoE 'FUN_0[0-9a-f]{7}' src layout/MMI3GApplication.cobjects", shell=True, capture_output=True, text=True).stdout
have = set(x[4:] for x in txt.split())
FLAGS = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
cands = []
for a in sorted(f):
    if not lo <= a < hi or a in have:
        continue
    n, ss, cs = f[a]
    if 10 <= n <= 24 and len(cs) == 2 and cs[0] == "0807e738" and not ss:
        cands.append(a)
print(len(cands), "candidates")


def ins_of(a):
    t = open(D + "FUN_%s.S" % a).read()
    return [re.sub(r"^08[0-9a-f]+ ", "", l.split("! ", 1)[1]) for l in t.split("\n") if l.startswith("\t.short")]


def gen(a, variant):
    ins = ins_of(a)
    txt = "\n".join(ins)
    size = None
    for l in ins:
        m = re.match(r"mov #(\d+),r4$", l)
        if m:
            size = int(m.group(1))
        m = re.match(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)$", l)
        if m:
            size = int(m.group(1), 16)
    ctor = f[a][2][1].zfill(8)
    ci = next(i for i, l in enumerate(ins) if l.startswith("jsr @r1"))
    pre = []
    for l in ins[ci - 4:ci + 2]:
        m = re.match(r"mov r(\d+),r([567])$", l)
        if m:
            pre.append(int(m.group(2)))
    nargs = max(pre) - 4 if pre else 0
    ptypes = {"i": "int", "r": "const int &", "u": "unsigned", "p": "void *"}[variant[0]]
    params = ", ".join("%s a%d" % (ptypes, i) for i in range(nargs))
    cargs = ", ".join("a%d" % i for i in range(nargs))
    ln = len(a) + 1
    cty = {"i": "i", "r": "RKi", "u": "j", "p": "Pv"}[variant[0]] * nargs
    sym = "_ZN%dT%sC1E%s=0x%s" % (ln, a, cty if nargs else "v", ctor)
    sym += " _ZN%dT%snwEj=0x0807e738" % (ln, a)
    body = "struct T%s {\n    T%s(%s);\n    void *operator new(unsigned size) throw();\n    char m_[%d];\n};\n\n" % (a, a, params if nargs else "", size)
    body += "T%s *create%s(%s) __asm__(\"FUN_%s\");\n\nT%s *create%s(%s)\n{\n    return new T%s(%s);\n}\n\n" % (a, a, params, a, a, a, params, a, cargs)
    return body, sym


good = []
for a in cands:
    for v in ("i", "r", "u", "p"):
        try:
            body, sym = gen(a, v)
        except Exception as e:
            break
        open("out/fact_try.cc", "w").write(FLAGS + "/* asmtree-syms: %s */\n\n" % sym + body)
        if clscheck.check("out/fact_try.cc", None, False):
            good.append((body, sym))
            break
open(out, "w").write(FLAGS + "/* asmtree-syms: %s */\n\n" % " ".join(s_ for b, s_ in good) + "".join(b for b, s_ in good))
print(len(good), "of", len(cands))
