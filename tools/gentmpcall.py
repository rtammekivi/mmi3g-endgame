"""Generate hb/tmpCallAll.cc: `R f(this, ..) { T tmp; R r = g(this, ..., &tmp); ~tmp; return r; }` wrappers (default-constructed local, one call that takes its address, destructor). Keeps only functions that match. Run in nix develop: gentmpcall.py <out.cc>"""
import glob, os, re, sys
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */\n"


def cand(path, a):
    t = open(path).read()
    ins = []
    for l in t.split("\n"):
        if l.startswith("\t.short"):
            m = re.search(r"! [0-9a-f]{8} (.*)$", l)
            ins.append(re.sub(r"\s+", " ", m.group(1).split(" !")[0]).strip())
    if ins[:2] != ["mov.l r8,@-r15", "mov r4,r8"] or len(ins) > 30:
        return None
    pool = re.findall(r"\.(?:u)?a?long (\S+)\t", t)
    if len(pool) != 3 or not all(p.startswith("FUN_") for p in pool):
        return None
    fi = [i for i, x in enumerate(ins) if x.startswith("add #-")]
    if len(fi) != 1:
        return None
    n = int(re.fullmatch(r"add #-(\d+),r15", ins[fi[0]]).group(1))
    j = [i for i, x in enumerate(ins) if x.startswith("jsr ")]
    if len(j) != 3:
        return None
    mid = ins[j[0] + 2: j[1] + 2]
    args = {}
    for x in mid:
        m = re.fullmatch(r"mov r14,r([567])", x)
        if m:
            args[int(m.group(1))] = "tmp"
        m = re.fullmatch(r"mov #(-?\d+),r([567])", x)
        if m:
            args[int(m.group(2))] = m.group(1)
    ret = "mov r8,r0" in ins[j[2] + 2:] or "mov r0,r8" in ins[j[1] - 2: j[1] + 3]
    return n, pool, args, ret


def emit(a, n, pool, args, ret):
    ctor, mid, dtor = pool
    E = "E" + a
    ln = len(E)
    ps = []
    cs = []
    for r in sorted(args):
        if args[r] == "tmp":
            ps.append("%s *" % E)
            cs.append("&tmp")
        else:
            ps.append("int")
            cs.append(args[r])
    rt = "int" if ret else "void"
    sig = "%s f%s(void *self)" % (rt, a)
    call = "mid%s(self%s);" % (a, "".join(", " + c for c in cs))
    body = ("struct %s {\n    %s();\n    ~%s();\n    char m_d[%d];\n};\n\n"
            "%s mid%s(void *self%s) __asm__(\"%s\");\n\n"
            "%s __asm__(\"FUN_%s\");\n\n%s\n{\n    %s tmp;\n    %s%s\n}\n"
            % (E, E, E, n, rt, a, "".join(", " + p for p in ps), mid, sig, a, sig, E, "return " if ret else "", call))
    syms = "_ZN%d%sC1Ev=0x%s _ZN%d%sD1Ev=0x%s" % (ln, E, ctor[4:], ln, E, dtor[4:])
    return body, syms


items = []
for f in sorted(glob.glob(d + "FUN_*.S")):
    a = os.path.basename(f)[4:12]
    try:
        c = cand(f, a)
        e = emit(a, *[c[0], c[1], c[2], c[3]]) if c else None
    except Exception:
        e = None
    if e:
        items.append((a, e))
print(len(items), "candidates")
good = []
for a, (b, s) in items:
    open("out/tc_try.cc", "w").write(HEAD + "/* asmtree-syms: %s */\n\n" % s + b)
    if clscheck.check("out/tc_try.cc", None, False):
        good.append((b, s))
open(sys.argv[1], "w").write(HEAD + "/* asmtree-syms: %s */\n\n" % " ".join(s for b, s in good) + "\n".join(b for b, s in good))
print(len(good), "of", len(items))
