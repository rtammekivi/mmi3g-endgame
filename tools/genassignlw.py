"""Generate `operator=` of a struct holding an int and a short or char (identity test, two field copies, returns this): genassignlw.py <out.cc> <address file or comma list>; keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, "tools")
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n\n"
TPL3 = """struct X@A@ {
    int m_;
    X@A@ &operator=(const X@A@ &o) __asm__("FUN_@C@");
};
struct S@A@ {
    int m_0;
    X@A@ m_4;
    S@A@ &operator=(const S@A@ &o) __asm__("FUN_@A@");
};

S@A@ &S@A@::operator=(const S@A@ &o)
{
    if (this != &o) {
        m_0 = o.m_0;
        m_4 = o.m_4;
    }
    return *this;
}

"""
TPL2 = """struct S@A@ {
    int m_0;
    CHBString m_4;
    S@A@ &operator=(const S@A@ &o) __asm__("FUN_@A@");
};

S@A@ &S@A@::operator=(const S@A@ &o)
{
    if (this != &o) {
        m_0 = o.m_0;
        m_4 = o.m_4;
    }
    return *this;
}

"""
TPL = """struct S@A@ {
    int m_0;
    @T@ m_4;
    S@A@ &operator=(const S@A@ &o) __asm__("FUN_@A@");
};

S@A@ &S@A@::operator=(const S@A@ &o)
{
    if (&o != this) {
        m_0 = o.m_0;
        m_4 = o.m_4;
    }
    return *this;
}

"""


def build(its):
    return HEAD + '#include "CHBString.h"\n\n' + "".join((TPL2 if ty == "str" else TPL3 if ty.startswith("FUN_") else TPL).replace("@A@", a).replace("@C@", ty[4:]).replace("@T@", ty) for a, ty in its)


items = []
for a in addrs:
    try:
        t = open(D + "FUN_%s.S" % a).read()
    except OSError:
        continue
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    cm = re.findall(r"mov\.l 0x[0-9a-f]+,r0 ! ([0-9a-f]+)", t)
    pool = ["FUN_" + c.zfill(8) for c in cm]
    ty = ("str" if pool == ["FUN_080641d0"] else pool[0]) if len(ins) == 18 and len(pool) <= 1 else "short" if "mov.w @r5,r1" in ins else "char" if "mov.b @r5,r1" in ins else None
    if "mov.l @r5+,r1" not in ins or ty is None or len(ins) != (18 if ty == "str" or ty.startswith("FUN_") else 16):
        continue
    items.append((a, ty))
open(out, "w").write(build(items))
buf = io.StringIO()
with contextlib.redirect_stdout(buf):
    clscheck.check(out, None, True)
res = buf.getvalue()
bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", res))
if "rror" in res and not bad:
    print(res[:1500])
    sys.exit(1)
good = [x for x in items if x[0] not in bad]
open(out, "w").write(build(good))
print("matched", len(good), "of", len(items))
