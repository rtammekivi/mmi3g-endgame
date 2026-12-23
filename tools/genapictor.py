"""Generate DSI API constructors that register named descriptors (base ctor FUN_08f72544, vtable store, then per entry a descriptor local built from an init pair, a CHBString name and FUN_08f72de4): genapictor.py <out.cc> [GEN_ONLY file of addresses]; keeps functions that match."""
import glob, os, re, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else None
out = sys.argv[1]
FLAGS = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"


def sym(v):
    return ("s_%08x" if v < 0x09a2acd4 else "d_%08x") % v


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) if "! " in l else None for l in t.split("\n") if l.startswith("\t.short")]
    loads = []
    for l in t.split("\n"):
        m = re.match(r"\t\.short 0x[0-9a-f]{4}\t! [0-9a-f]+ mov\.l 0x[0-9a-f]+,r\d+ ! ([0-9a-f]+)$", l)
        if m:
            loads.append(int(m.group(1), 16))
    pool = re.findall(r"\.(?:u)?a?long (\S+)", t)
    if "FUN_08f72544" not in pool or "FUN_08f72de4" not in pool or "FUN_08078040" not in pool:
        return None
    if loads.count(0x8f72de4) < 1:
        return None
    return loads


def build(a, loads):
    if 0x8f72544 not in loads[:3]:
        return None
    rest = [v for v in loads if v not in (0x8f72544, 0x8078040, 0x8f72de4, 0x8077774)]
    if len(rest) < 4:
        return None
    vt = rest[0]
    dctor = None
    for v in rest[1:]:
        if v < 0x09000000:
            dctor = v
    if dctor is None:
        return None
    data = [v for v in rest[1:] if v >= 0x09000000]
    if len(data) % 2:
        return None
    pairs = [(data[i], data[i + 1]) for i in range(0, len(data), 2)]
    return vt, dctor, pairs


def emit(a, vt, dctor, pairs, ret="void"):
    u = "A" + a
    dn = "D" + a
    s = "struct %s {\n    %s(void *owner, int a, int b);\n    int m_0[4];\n};\n\n" % (dn, dn)
    s += "class %s {\npublic:\n    void base() __asm__(\"FUN_08f72544\");\n    %s add(const CHBString &name, const %s &d) __asm__(\"FUN_08f72de4\");\n};\n\n" % (u, ret, dn)
    s += "extern char vt%s[] __asm__(\"%s\");\n" % (a, sym(vt))
    for i, (p, n) in enumerate(pairs):
        s += "extern const InitPair init%s_%d __asm__(\"%s\");\nextern const char name%s_%d[] __asm__(\"%s\");\n" % (a, i, sym(p), a, i, sym(n))
    s += "\nvoid FUN_%s(%s *self) __asm__(\"FUN_%s\");\nvoid FUN_%s(%s *self)\n{\n    self->base();\n    *(char **)self = vt%s;\n" % (a, u, a, a, u, a)
    for i in range(len(pairs)):
        s += "    %s d%d(self, init%s_%d.a, init%s_%d.b);\n    self->add(CHBString(name%s_%d), d%d);\n" % (dn, i, a, i, a, i, a, i, i)
    s += "}\n\n"
    return s


def syms(items):
    r = ["_ZN9CHBStringC1EPKc=0x08078040", "_ZN9CHBStringD1Ev=0x08077774"]
    for a, (vt, dctor, pairs) in items:
        dn = "D" + a
        r.append("_ZN%d%sC1EPvii=0x%08x" % (len(dn), dn, dctor))
    return " ".join(r)


cands = {}
for f in sorted(glob.glob(D + "FUN_*.S")):
    a = os.path.basename(f)[4:12]
    if GEN_ONLY is not None and a not in GEN_ONLY:
        continue
    loads = parse(a)
    if loads is None:
        continue
    b = build(a, loads)
    if b:
        cands[a] = b


def write(items, path, rets={}):
    open(path, "w").write(FLAGS + "/* asmtree-syms: %s */\n#include \"CHBString.h\"\n\nstruct InitPair {\n    int a;\n    int b;\n};\n\n" % syms(items) + "".join(emit(a, *b, ret=rets.get(a, "void")) for a, b in items))


items = sorted(cands.items())
rets = {}


def run(items, rets):
    write(items, "out/apictor_try.cc", rets)
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check("out/apictor_try.cc", None, True)
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", buf.getvalue()))
    if "error" in buf.getvalue() and not bad:
        print(buf.getvalue()[:1500])
        sys.exit(1)
    return bad


bad = run(items, rets)
if bad:
    for a in bad:
        rets[a] = "int"
    bad2 = run(items, rets)
    bad = bad2
good = [(a, b) for a, b in items if a not in bad]
write(good, out, rets)
print("%d candidates, %d match" % (len(items), len(good)))
