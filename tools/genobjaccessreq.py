"""Generate the CSGObjectAccessDevice request senders (new request, api call): genobjaccessreq.py <out.cc> <lo> <hi> <class name>."""
import re, sys, os, glob
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
OUT = sys.argv[1]
LO, HI = int(sys.argv[2], 16), int(sys.argv[3], 16)
CLS = sys.argv[4]
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: %s */

struct %sCallbacks {
    int newRequest() __asm__("FUN_0806fb00");
};

"""


def ins_of(a):
    t = open(D + "FUN_%s.S" % a).read()
    return [re.sub(r"^0[0-9a-f]{7} ", "", l.split("! ", 1)[1]) for l in t.split("\n") if l.startswith("\t.short")]


def parse(a):
    ins = ins_of(a)
    txt = "\n".join(ins)
    if "! 806fb00" not in txt or "! 807e738" not in txt:
        return None
    pool = re.findall(r"! ([0-9a-f]+)$", txt, re.M)
    jf = next(i for i, l in enumerate(ins) if "! 806fb00" in l)
    pre = ins[:jf]
    r2p = {}
    for l in pre:
        m = re.match(r"mov r([567]),r(\d+)$", l)
        if m and int(m.group(2)) >= 8:
            r2p[int(m.group(2))] = "r" + m.group(1)
    nidx = next(i for i, l in enumerate(ins) if "! 807e738" in l)
    size = int(re.match(r"mov #(\d+),r4$", ins[nidx + 2]).group(1))
    ctor = None
    for l in ins[nidx:nidx + 8]:
        m = re.match(r"mov\.l 0x[0-9a-f]+,r1 ! ([0-9a-f]+)$", l)
        if m:
            ctor = m.group(1)
            break
    # after the ctor block (label after jsr @r1; mov r9,r5)
    cj = next(i for i, l in enumerate(ins) if i > nidx and l.startswith("jsr @r1"))
    rest = ins[cj + 2:]
    # determine target and args
    off = re.search(r"mov\.w 0x[0-9a-f]+,r1 ! ([0-9a-f]+)", "\n".join(rest))
    off = int(off.group(1), 16) if off else None
    thisadd = None
    tgt = None
    for l in rest:
        m = re.match(r"mov\.l 0x[0-9a-f]+,r([01]) ! ([0-9a-f]+)$", l)
        if m and m.group(2) not in ("807e738",):
            tgt = m.group(2)
    args = {}
    stack = None
    for l in rest:
        m = re.match(r"mov r(\d+),r([567])$", l)
        if m:
            args[int(m.group(2))] = m.group(1)
        if l == "mov.l r8,@r15":
            stack = "req"
    if off is None or tgt is None:
        return None
    cb = []
    for r in (5, 6, 7):
        if r in args:
            s = int(args[r])
            cb.append("req" if s == 8 else r2p.get(s))
    return dict(r0=bool(re.search(r"mov\.l 0x[0-9a-f]+,r0 ! " + tgt + "$", txt, re.M)), a=a, size=size, ctor=ctor.zfill(8), off=off, tgt=tgt.zfill(8), cb=cb, stack=stack, r2p=r2p, sib=("jmp @r1" in txt))


def emit(p):
    a = p["a"]
    cb = p["cb"]
    npar = max([int(x[1]) - 4 for x in cb if x and x != "req"] + [0])
    names = ["p%d" % i for i in range(npar)]
    argl = []
    for x in cb:
        argl.append("req" if x == "req" else names[int(x[1]) - 5])
    if p["stack"]:
        argl.append("req")
    sig = ", ".join("int " + n for n in names)
    ptypes = ", ".join(["int"] * npar)
    sym = "_ZN%dReq%sC1Ei=0x%s _ZN%dReq%snwEj=0x0807e738" % (len(a) + 3, a, p["ctor"].zfill(8), len(a) + 3, a)
    d = "struct Req%s {\n    Req%s(int id);\n    void *operator new(unsigned size) throw();\n    char m_0[%d];\n};\n\n" % (a, a, p["size"])
    d += "struct %sApi%s {\n    %s call(%s) __asm__(\"FUN_%s\");\n};\n\n" % (CLS, a, "int" if p["r0"] else "void", ", ".join(["int"] * 0 + [("int" if x != "req" else "Req%s *" % a) for x in cb] + (["Req%s *" % a] if p["stack"] else [])), p["tgt"])
    fn = "void %s::req%s(%s)\n{\n    int id = callbacks()->newRequest();\n    Req%s *req = new Req%s(id);\n    api%s()->call(%s);\n}\n\n" % (CLS, a, sig, a, a, a, ", ".join(argl))
    decl = '    void req%s(%s) __asm__("FUN_%s");\n' % (a, sig, a)
    mem = "    %sApi%s *api%s() { return (%sApi%s *)((char *)this + %d); }\n" % (CLS, a, a, CLS, a, p["off"])
    return sym, d, decl, mem, fn


cands = []
for f in sorted(glob.glob(D + "FUN_*.S")):
    a = os.path.basename(f)[4:12]
    if not LO <= int(a, 16) < HI:
        continue
    try:
        p = parse(a)
    except Exception as e:
        p = None
    if p:
        cands.append(p)
print(len(cands), "candidates")


def build(ps):
    syms = " ".join(e[0] for e in ps)
    s = HEAD % (syms, CLS)
    s += "".join(e[1] for e in ps)
    s += "class %s {\npublic:\n" % CLS + "".join(e[2] for e in ps) + "\nprivate:\n    %sCallbacks *callbacks() { return (%sCallbacks *)((char *)this + 20); }\n" % (CLS, CLS)
    s += "".join(e[3] for e in ps) + "    char m_0[20];\n};\n\n" + "".join(e[4] for e in ps)
    return s


good = []
for p in cands:
    try:
        e = emit(p)
    except Exception:
        continue
    open(OUT, "w").write(build([e]))
    ok = clscheck.check(OUT, None, False)
    print(p["a"], ok, p["cb"], p["stack"], p["off"], p["tgt"])
    if ok:
        good.append(e)
if not os.environ.get("KEEP"):
    open(OUT, "w").write(build(good))
print(len(good), "of", len(cands))
