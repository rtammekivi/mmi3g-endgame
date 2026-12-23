"""Generate the traced SA request handlers of `FUN_090e7c98`'s shape: `trace; if (!sub().m_y) assert; if (!test(p, z)) { sub().m_y->put(p, this + 148); info(msgA, name(), value(p)); } else info(msgB, name(), value(p))`: genreqtest.py <out.cc> <address file or comma list>; keeps functions that match."""
import re, sys, os, io, contextlib
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ""))
import clscheck

D = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
out = sys.argv[1]
addrs = open(sys.argv[2]).read().split() if os.path.exists(sys.argv[2]) else sys.argv[2].split(",")
HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

"""
T = """extern const CHBTraceInfo trace{a} __asm__("d_{trace}");
extern const char file{a}[] __asm__("s_{file}");
extern const char msgA{a}[] __asm__("s_{ma}");
extern const char msgB{a}[] __asm__("s_{mb}");

struct P{a} {{
}};

struct Y{a} {{
    void put(P{a} *p, void *q) __asm__("FUN_{put}");
}};

struct S{a} {{
    void f(P{a} *p) __asm__("FUN_{a}");
    int test(P{a} *p, int z) __asm__("FUN_086fd088");
    int name() __asm__("FUN_086fcfd8");
    int value(P{a} *p) __asm__("FUN_086fd0ec");
    struct Sub {{ char m_pad[56]; Y{a} *m_y; }};
    Sub &sub() {{ return *(Sub *)((char *)this + 124); }}
}};

void S{a}::f(P{a} *p)
{{
    CHBTrace trace(&trace{a});
    if (!sub().m_y)
        hbAssertFailed({line}, file{a});
    if (!test(p, {z})) {{
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA{a}, n, value(p));
    }} else {{
        int n = name();
        trace.info(msgB{a}, n, value(p));
    }}
}}

"""


TB = """extern const CHBTraceInfo trace{a} __asm__("d_{trace}");
extern const char file{a}[] __asm__("s_{file}");
extern const char msgA{a}[] __asm__("s_{ma}");
extern const char msgB{a}[] __asm__("s_{mb}");

struct In{a} {{
    char m_pad[{ioff}];
    int m_f;
}};

struct Y{a} {{
    void put(unsigned p, void *q) __asm__("FUN_{put}");
    char m_pad[{boff}];
    In{a} m_in;
}};

struct S{a} {{
    void f(unsigned p) __asm__("FUN_{a}");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_{req}");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub {{ char m_pad[56]; Y{a} *m_y; }};
    Sub &sub() {{ return *(Sub *)((char *)this + 124); }}
}};

void S{a}::f(unsigned p)
{{
    CHBTrace trace(&trace{a});
    if (!sub().m_y)
        hbAssertFailed({line}, file{a});
    if (p == {const})
        req(p, sub().m_y->m_in.m_f == {cmp});
    if (!test(p, {z})) {{
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA{a}, n, value(p));
    }} else {{
        int n = name();
        trace.info(msgB{a}, n, value(p));
    }}
}}

"""


def parse(a):
    t = open(D + "FUN_%s.S" % a).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    txt = "\n".join(ins)
    if ins[:4] != ["mov.l r8,@-r15", "mov.l r9,@-r15", "mov r4,r9", "mov.l r10,@-r15"]:
        return None
    pl = [m.zfill(8) for m in re.findall(r"mov\.l 0x[0-9a-f]+,r\d+ ! ([0-9a-f]+)", txt)]
    if "cmp/eq r1,r10" in txt:
        if len(pl) != 14 or pl[0] != "08079758" or pl[2] != "08084cfc" or pl[6] != "086fd088" or pl[7] != "086fcfd8" or pl[8] != "086fd0ec" or pl[9] != "08079ddc" or pl[13] != "0807970c":
            return None
        zi = re.search(r"mov #(-?\d+),r6\n", txt)
        ln = re.search(r"mov #(\d+),r4\n", txt)
        wl = re.search(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)", txt)
        bo = re.search(r"add #(\d+),r1\nmov\.l @\((\d+),r1\),r0\n", txt)
        cm = re.search(r"cmp/eq #(-?\d+),r0\n", txt)
        if not (zi and (ln or wl) and bo and cm):
            return None
        line = ln.group(1) if ln else str(int(wl.group(1), 16))
        return dict(b=1, a=a, trace=pl[1], file=pl[3], const="0x" + pl[4], req=pl[5], put=pl[10], ma=pl[11], mb=pl[12], z=zi.group(1), line=line, boff=bo.group(1), ioff=bo.group(2), cmp=cm.group(1))
    if len(pl) != 12 or pl[0] != "08079758" or pl[2] != "08084cfc" or pl[4] != "086fd088" or pl[5] != "086fcfd8" or pl[6] != "086fd0ec" or pl[7] != "08079ddc" or pl[11] != "0807970c":
        return None
    zi = re.search(r"mov #(-?\d+),r6\n", txt)
    ln = re.search(r"mov #(\d+),r4\n", txt)
    if not zi or not ln:
        return None
    return dict(b=0, a=a, trace=pl[1], file=pl[3], put=pl[8], ma=pl[9], mb=pl[10], z=zi.group(1), line=ln.group(1))


items = []
for a in addrs:
    try:
        r = parse(a)
    except OSError:
        continue
    if r:
        items.append((a, r))


def build(its):
    return HEAD + "".join((TB if r["b"] else T).format(**r) for a, r in its)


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
if os.environ.get("KEEP_ALL"):
    open(out[:-3] + "_all.cc", "w").write(build(items))
open(out, "w").write(build(good))
print("matched", len(good), "of", len(items), "bad", sorted(bad))
