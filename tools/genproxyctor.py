"""Generate constructors of CHBProxy-style classes: D(a, b) : Base(a, b, kind, info(), x, y) with the vptr set afterwards (info getter, base constructor, kind and the two stack words from the asm), with and without a member that has an inline empty constructor; keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    if len(ins) != 34 and len(ins) != 32:
        return None
    if ins[0] != "mov.l r8,@-r15":
        return None
    regs = {}
    st = {}
    info = base = vt = kind = None
    seq = list(ins)
    for i in range(len(seq) - 1):
        if seq[i].startswith("jsr @r") and re.match(r"(mov|add) ", seq[i + 1]):
            seq[i], seq[i + 1] = seq[i + 1], seq[i]
    ncall = 0
    this = None
    for l in seq:
        m = re.match(r"mov r4,r(\d+)$", l)
        if m and this is None:
            this = m.group(1)
            continue
        m = re.match(r"mov\.l 0x[0-9a-f]+,r(\d+) ! ([0-9a-f]+)$", l)
        if m:
            regs[m.group(1)] = ("p", m.group(2).zfill(8))
            continue
        m = re.match(r"mov #(-?\d+),r(\d+)$", l)
        if m:
            if m.group(2) == "7":
                kind = int(m.group(1))
            else:
                regs[m.group(2)] = ("c", int(m.group(1)))
            continue
        m = re.match(r"mov r(\d+),r(\d+)$", l)
        if m and m.group(1) == this:
            if m.group(2) not in ("4",):
                regs[m.group(2)] = ("t", 0)
            continue
        m = re.match(r"add #(\d+),r(\d+)$", l)
        if m and regs.get(m.group(2), (None,))[0] == "t":
            regs[m.group(2)] = ("t", regs[m.group(2)][1] + int(m.group(1)))
            continue
        m = re.match(r"mov\.l r(\d+),@\((4|8),r15\)$", l)
        if m:
            st[int(m.group(2))] = regs.get(m.group(1))
            continue
        m = re.match(r"jsr @r(\d+)$", l)
        if m:
            c = regs.get(m.group(1))
            ncall += 1
            if ncall == 1:
                info = c[1]
            elif ncall == 2:
                base = c[1]
            else:
                return None
            continue
        m = re.match(r"mov\.l r(\d+),@r%s$" % this, l) if this else None
        if m:
            vt = regs.get(m.group(1))
            continue
    if ncall != 2 or kind is None or info is None or base is None or vt is None or vt[0] != "p" or 4 not in st or 8 not in st:
        return None
    if any(v is None or v[0] not in ("c", "t") for v in st.values()):
        return None
    return info, base, kind, st, vt[1]


def expr(v):
    return str(v[1]) if v[0] == "c" else ("(int)this + %d" % v[1] if v[1] else "(int)this")


def build(its):
    syms = []
    s = ""
    for a, (info, base, kind, st, vt), variant in its:
        vtb = "%08x" % (int(vt, 16) - 8)
        syms.append("_ZN9B%sC2EiiiPiii=0x%s _ZN9D%sC1Eii=0x%s _ZTV9D%s=0x%s" % (a, base, a, a, a, vtb))
        s += 'int *info%s() __asm__("FUN_%s");\n' % (a, info)
        s += "class B%s {\npublic:\n    B%s(int a, int b, int kind, int *i, int x, int y);\n    virtual ~B%s();\n    char m_[96];\n};\n" % (a, a, a)
        s += "class D%s : public B%s {\npublic:\n    D%s(int a, int b);\n    virtual void f();\n%s};\n" % (a, a, a, "    E m_e;\n" if variant else "")
        s += "D%s::D%s(int a, int b) : B%s(a, b, %d, info%s(), %s, %s)\n{\n}\n\n" % (a, a, a, kind, a, expr(st[4]), expr(st[8]))
    return HEAD + "/* asmtree-syms: %s */\nstruct E {\n    E() {}\n};\n\n" % " ".join(syms) + s


items = []
for a in addrs:
    try:
        r = parse(a)
    except OSError:
        continue
    if r:
        items.append((a, r))


def badset(its):
    open(out, "w").write(build(its))
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check(out, None, True)
    res = buf.getvalue()
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
    if "rror" in res and not bad:
        print(res[:1500])
        sys.exit(1)
    return bad


good = []
left = items
for variant in (0, 1):
    its = [(a, r, variant) for a, r in left]
    if not its:
        break
    bad = badset(its)
    good += [x for x in its if x[0] not in bad]
    left = [(a, r) for a, r in left if a in bad]
good.sort()
open(out, "w").write(build(good))
print("matched", len(good), "of", len(items), "bad", sorted(a for a, _ in left)[:20])
