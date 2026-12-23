"""Generate bt/CBTFactoryInst.cc-style sources for `new T(m[1], .., m[k])` factories read from the asm tree (out/build-hnav/
MMI3GApplication/asm/seg0): size, constructor address and argument count come from the function; keeps only functions
that match. Run from the repo root inside nix develop: GEN_ONLY=<addr list> genfactory.py <out.cc>"""
import glob, re, os, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else None
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */\n"
feat = {}
for addr in sorted(GEN_ONLY or []):
    f = d + "FUN_%s.S" % addr
    if not os.path.exists(f):
        continue
    t = open(f).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    pool = re.findall(r"\.u?a?long (FUN_[0-9a-f]+)", t)
    if len(pool) != 2 or pool[0] != "FUN_0807e738":
        continue
    m = re.match(r"mov #(\d+),r4$", ins[4]) if len(ins) > 4 else None
    if not m:
        continue
    offs = sorted(int(x) for x in re.findall(r"mov\.l @\((\d+),r9\),r[567]$", "\n".join(ins), re.M))
    if not offs or offs != [4 * (i + 1) for i in range(len(offs))]:
        continue
    feat[addr] = (int(m.group(1)), pool[1][4:], len(offs))


def emit(a, size, ctor, k):
    S = "S" + a
    args = ", ".join("int a%d" % i for i in range(k))
    return ("struct %s { %s(%s); char m_d[%d]; };\n%s *create%s(const int *m) __asm__(\"FUN_%s\");\n"
            "%s *create%s(const int *m) { return new %s(%s); }\n") % (
        S, S, args, size, S, a, a, S, a, S, ", ".join("m[%d]" % (i + 1) for i in range(k)))


def build(items, path):
    syms = " ".join("_ZN%d%sC1E%s=0x%s" % (len(a) + 1, "S" + a, "i" * k, c) for a, (s, c, k) in items)
    body = HEAD + "/* asmtree-syms: _Znwj=0x0807e738 %s */\nvoid *operator new(unsigned size) throw();\n\n" % syms
    body += "\n".join(emit(a, s, c, k) for a, (s, c, k) in items)
    open(path, "w").write(body)


items = sorted(feat.items())
build(items, "out/fac_try.cc")
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/fac_try.cc", None, True)
out = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
if "error" in out and not bad:
    print(out[:1500])
good = [(a, v) for a, v in items if a not in bad]
print("candidates", len(items), "matched", len(good), "differ", sorted(bad))
build(good, sys.argv[1])
