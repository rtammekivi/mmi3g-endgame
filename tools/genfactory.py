"""Generate the `new T(args)` factory functions (null-checked operator new, then constructor): genfactory.py <out.cc> <lo> <hi> over a hex address range; keeps functions that match."""
import re, sys, os, pickle, subprocess
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
lo, hi = sys.argv[2], sys.argv[3]
s, f = pickle.load(open('out/asmindex.pkl', 'rb'))
txt = subprocess.run("grep -rhoE 'FUN_0[0-9a-f]{7}' src layout/MMI3GApplication.hnav.cobjects", shell=True, capture_output=True, text=True).stdout
have = set()
FLAGS = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
cands = []
for a in sorted(f):
    if not lo <= a < hi or a in have:
        continue
    n, ss, cs = f[a]
    if 10 <= n <= 30 and len(cs) == 2 and cs[0] == "0807e738" and not ss:
        cands.append(a)
print(len(cands), "candidates")


def ins_of(a):
    t = open(D + "FUN_%s.S" % a).read()
    return [re.sub(r"^0[0-9a-f]{7} ", "", l.split("! ", 1)[1]) for l in t.split("\n") if l.startswith("\t.short")]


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
    boff = None
    for i, l in enumerate(ins):
        m = re.match(r"add #(\d+),r0$", l)
        if m and "mov r8,r0" in ins[max(0, i - 1):i]:
            boff = int(m.group(1))
        m = re.match(r"mov\.w 0x[0-9a-f]+,r0 ! ([0-9a-f]+)$", l)
        if m and i + 1 < len(ins) and ins[i + 1] == "add r8,r0":
            boff = int(m.group(1), 16)
    ci = next(i for i, l in enumerate(ins) if l.startswith("jsr @r1"))
    pre = []
    for l in ins[ci - 4:ci + 2]:
        m = re.match(r"mov r(\d+),r([567])$", l)
        if m:
            pre.append(int(m.group(2)))
    nargs = max(pre) - 4 if pre else 0
    inmap = {}
    for l in ins[:ci]:
        m = re.match(r"mov r([4-7]),r(\d+)$", l)
        if m and int(m.group(2)) >= 8:
            inmap[int(m.group(2))] = int(m.group(1)) - 4
    dests = {}
    for l in ins[ci - 4:ci + 2]:
        m = re.match(r"mov r(\d+),r([567])$", l)
        if m:
            dests[int(m.group(2))] = inmap.get(int(m.group(1)))
    order = [dests[k] for k in sorted(dests)]
    if not order or None in order or sorted(order) != list(range(len(order))) and False:
        order = list(range(nargs))
    nparams = max(order) + 1 if order else 0
    consts = []
    cty_c = ""
    ctor_params = None
    if nargs == 0 and variant == "i":
        t = open(D + "FUN_%s.S" % a).read()
        pool = {}
        for l in t.split("\n"):
            m = re.match(r"\t\.(?:u)?a?long (\S+)\t! ([0-9a-f]+)", l)
            if m:
                pool[int(m.group(2), 16)] = m.group(1)
        raw = [l for l in t.split("\n") if l.startswith("\t.short")]
        regs = {}
        for l in raw[max(0, ci - 6):ci + 2]:
            m = re.search(r"! ([0-9a-f]{8}) mov #(-?\d+),r([567])$", l.strip())
            if m:
                regs[int(m.group(3))] = ("int", m.group(2))
            m = re.search(r"! ([0-9a-f]{8}) mov\.l 0x([0-9a-f]+),r([567]) !", l)
            if m:
                v = pool.get(int(m.group(2), 16))
                if v is None:
                    raise Exception("nopool")
                if v.startswith("0x"):
                    v = "d_%08x" % int(v, 16)
                regs[int(m.group(3))] = ("ptr", v)
        consts = [regs[k] for k in sorted(regs)]
    ptypes = {"i": "int", "r": "const int &", "u": "unsigned", "p": "void *"}[variant[0]]
    params = ", ".join("%s a%d" % (ptypes, i) for i in range(nparams))
    cargs = ", ".join("a%d" % i for i in order)
    cparams = ", ".join(ptypes for i in order)
    pre_decl = ""
    if consts:
        ps, cs, ms = [], [], ""
        for k, (ty, v) in enumerate(consts):
            if ty == "int":
                ps.append("int"); cs.append(v); ms += "i"
            else:
                pre_decl += 'extern char K%s_%d[] __asm__("%s");\n' % (a, k, v)
                ps.append("const char *"); cs.append("K%s_%d" % (a, k)); ms += "PKc"
        ctor_params, cargs, cty_c = ", ".join(ps), ", ".join(cs), ms
        nargs = 0
    ln = len(a) + 1
    cty = {"i": "i", "r": "RKi", "u": "j", "p": "Pv"}[variant[0]] * nargs
    sym = "_ZN%dT%sC1E%s=0x%s" % (ln, a, cty if nargs else (cty_c if consts else "v"), ctor)
    sym += " _ZN%dT%snwEj=0x0807e738" % (ln, a)
    if boff:
        body = pre_decl + "struct P%s { char m_[%d]; };\nstruct B%s { char m_[%d]; };\n\n" % (a, boff, a, size - boff)
        body += "struct T%s : P%s, B%s {\n    T%s(%s);\n    void *operator new(unsigned size) throw();\n};\n\n" % (a, a, a, a, (ctor_params if consts else cparams) if (nargs or consts) else "")
        body += "B%s *create%s(%s) __asm__(\"FUN_%s\");\n\nB%s *create%s(%s)\n{\n    return new T%s(%s);\n}\n\n" % (a, a, params, a, a, a, params, a, cargs)
    else:
        body = pre_decl + "struct T%s {\n    T%s(%s);\n    void *operator new(unsigned size) throw();\n    char m_[%d];\n};\n\n" % (a, a, (ctor_params if consts else cparams) if (nargs or consts) else "", size)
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
