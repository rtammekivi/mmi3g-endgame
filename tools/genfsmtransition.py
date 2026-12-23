"""Generate FSM transition(p, f, t) methods (trace the three state names, exitState(f), enterState(t), store the active substate) from the asm tree; keeps only functions that match. Usage inside nix develop: GEN_ONLY=<addr list> genfsmtransition.py <out.cc>"""
import re, os, sys, io, contextlib
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split())
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */\n#include \"CHBTrace.h\"\n\n"


def sym(a):
    a = a.zfill(8)
    return ("s_" if a[:4] in ("096f", "0965", "0966") else "d_") + a


def parse(addr):
    t = open(d + "FUN_%s.S" % addr).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    return t, ins


feat = {}
for a in sorted(GEN_ONLY):
    t, ins = parse(a)
    x = "\n".join(ins)
    try:
        info = re.search(r"mov\.l 0x[0-9a-f]+,r5 ! ([0-9a-f]+)\njsr @r1", x).group(1)
        names = re.search(r"mov\.l 0x[0-9a-f]+,r2 ! ([0-9a-f]+)", x).group(1)
        fmt = re.search(r"mov\.l 0x[0-9a-f]+,r5 ! ([0-9a-f]+)\nadd r10,r8", x).group(1)
        ex = re.search(r"mov\.l 0x[0-9a-f]+,r1 ! ([0-9a-f]+)\nadd #4,r15\nmov r10,r4", x).group(1)
        en = re.search(r"mov\.l 0x[0-9a-f]+,r1 ! ([0-9a-f]+)\nmov r10,r4\njsr @r1\nmov r9,r5", x).group(1)
        off = int(re.search(r"mov\.l r9,@\((\d+),r8\)", x).group(1))
    except AttributeError:
        print("parse fail", a)
        continue
    feat[a] = (info, names, fmt, ex, en, off)


def build(items, path):
    s = HEAD
    for a in items:
        info, names, fmt, ex, en, off = feat[a]
        s += 'extern const CHBTraceInfo trace%s __asm__("%s");\nextern const char *const names%s[] __asm__("%s");\nextern const char fmt%s[] __asm__("%s");\n' % (
            a, sym(info), a, sym(names), a, sym(fmt))
        s += """
class FSM%(a)s {
public:
    void transition(int p, int f, int t) __asm__("FUN_%(a)s");
    void exitState(int s) __asm__("FUN_%(ex)s");
    void enterState(int s) __asm__("FUN_%(en)s");

private:
    char m_0[%(off)d];
    int m_active[8];
};

void FSM%(a)s::transition(int p, int f, int t)
{
    CHBTrace trace(&trace%(a)s);
    trace.info(fmt%(a)s, names%(a)s[f], names%(a)s[t], names%(a)s[p]);
    exitState(f);
    enterState(t);
    m_active[p] = t;
}

""" % dict(a=a, ex=ex.zfill(8), en=en.zfill(8), off=off - 0)
    open(path, "w").write(s)


items = sorted(feat)
build(items, "out/ft_try.cc")
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check("out/ft_try.cc", None, True)
out = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
if "rror" in out and not bad:
    print(out[:2500])
    sys.exit(1)
good = [a for a in items if a not in bad]
print("candidates", len(items), "matched", len(good), "differ", sorted(bad))
if good:
    build(good, sys.argv[1])
