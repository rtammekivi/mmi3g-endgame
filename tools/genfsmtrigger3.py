"""Generate the single-transition FSM trigger functions (trace, state undefined assert, illegal call check, run-once loop with one isInState/transition arm, not-processed trace) for the asm functions in GEN_ONLY that have the shape of FUN_089770a8 (this + 0xfc state, this + 0x100 in-action flag); the state numbers, line numbers and strings come from the asm tree; keeps only functions that match. Run from the repo root inside nix develop: GEN_ONLY=<addr list> genfsmtrigger.py <out.cc>"""
import re, os, sys, io, contextlib, glob
sys.path.insert(0, "tools")
import clscheck

d = os.environ.get("GEN_ASM", "out/build-hnav/MMI3GApplication/asm/seg0/")
GEN_ONLY = set(open(os.environ["GEN_ONLY"]).read().split()) if os.environ.get("GEN_ONLY") else None
HEAD = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
R = r"mov\.l 0x[0-9a-f]+,r%s ! ([0-9a-f]+)"


def sym(a):
    a = a.zfill(8)
    return ("s_" if int(a, 16) < 0x09700000 and a[:4] in ("096f", "0965", "0966") else "d_") + a


def parse(addr):
    t = open(d + "FUN_%s.S" % addr).read()
    ins = [re.sub(r"^.*?! [0-9a-f]+ ", "", l) for l in t.split("\n") if l.startswith("\t.short")]
    return t, ins


def norm(ins):
    out = []
    for i in ins:
        i = re.sub(r"0x[0-9a-f]+", "A", i)
        i = re.sub(r"! [0-9a-f]+", "", i)
        i = re.sub(r"#-?\d+", "#N", i)
        out.append(i.strip())
    return tuple(out)


REFS = [norm(parse(a)[1]) for a in ("0881b060",)]
REF0 = norm(parse("0881b63c")[1])
feat = {}
for f in sorted(glob.glob(d + "FUN_*.S")):
    addr = os.path.basename(f)[4:12]
    if GEN_ONLY is not None and addr not in GEN_ONLY:
        continue
    t, ins = parse(addr)
    if norm(ins) != REF0 and (len(ins) != 107 or norm(ins) not in REFS):
        continue
    zero = norm(ins) == REF0
    x = "\n".join(ins)
    try:
        trace = re.search(R % "5", x).group(1)
        m = re.search((R % "5") + "\n" + (R % "6") + r"\njsr @r(?:9|11)", x)
        fmt, nameA = m.group(1), m.group(2)
        m = re.search(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)\n" + (R % "5") + r"\njsr @r1\nnop", x)
        line1, fileS = int(m.group(1), 16), m.group(2)
        m = re.search(r"mov\.w 0x[0-9a-f]+,r4 ! ([0-9a-f]+)\n" + (R % "5") + r"\njsr @r1\nmov r0,r6", x)
        line2 = int(m.group(1), 16)
        m = re.search(r"(?:" + (R % "7") + r"\n)?" + (R % "5") + "\n" + (R % "6") + r"\njsr @r1\nmov r8,r4", x)
        nameB, ifmt, cls = m.group(1) or nameA, m.group(2), m.group(3)
        undef = int(re.search(r"cmp/eq #(\d+),r0", x).group(1))
        if zero:
            s1 = par = fr = to = 0
        else:
            m = re.search(r"mov\.l r1,@\(44,r8\)\nmov #(\d+),r5", x)
            s1 = int(m.group(1))
            m = re.search(r"mov #(\d+),r5\nmov #(\d+),r6\njsr @r1\nmov #(\d+),r7", x)
            par, fr, to = int(m.group(1)), int(m.group(2)), int(m.group(3))
        m = re.search(R % "1" + r"\nshll2 r0\n" + (R % "5"), x)
        names, notp = m.group(1), m.group(2)
        if zero:
            isin = trn = "0"
        else:
            isin = re.search(R % "0" + r"\nmov r9,r4\nmov\.l r1,@\(44,r8\)", x).group(1)
            trn = re.search(R % "1" + r"\nmov #\d+,r5\nmov #\d+,r6\njsr @r1", x).group(1)
    except AttributeError:
        print("parse fail", addr)
        continue
    feat[addr] = dict(trace=trace, fmt=fmt, nameA=nameA, nameB=nameB, line1=line1, line2=line2, file=fileS, ifmt=ifmt, cls=cls,
                      zero=zero, undef=undef, s1=s1, par=par, fr=fr, to=to, names=names, notp=notp, isin=isin, trn=trn)

print("shape candidates", len(feat))


def emit(a, ft):
    ft = dict(ft, a=a, names=ft["names"].zfill(8))
    return (ZERO if ft["zero"] else FULL) % ft


ZERO = """extern const char *const stateNames[] __asm__("d_%(names)s");
void FSM%(a)s::trigger%(a)s()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt%(a)s, nameA%(a)s);
    if (m_sub.m_state == %(undef)d) {
        hbAssertFailed(%(line1)d, file%(a)s);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal%(a)s, class%(a)s, nameB%(a)s);
        hbErrorMsg(%(line2)d, file%(a)s, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            if (trace.isEnabled(8))
                trace.info(msgNotProc%(a)s, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}
"""

FULL = """extern const char *const stateNames[] __asm__("d_%(names)s");
void FSM%(a)s::trigger%(a)s()
{
    CHBTrace trace(&traceTrigger);
    trace.info(msgFmt%(a)s, nameA%(a)s);
    if (m_sub.m_state == %(undef)d) {
        hbAssertFailed(%(line1)d, file%(a)s);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal%(a)s, class%(a)s, nameB%(a)s);
        hbErrorMsg(%(line2)d, file%(a)s, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(%(s1)d)) {
                transition(%(par)d, %(fr)d, %(to)d);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc%(a)s, stateNames[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}
"""


def decls(a, ft):
    return """extern const char msgFmt%(a)s[] __asm__("%(fmt)s");
extern const char nameA%(a)s[] __asm__("%(nameA)s");
extern const char nameB%(a)s[] __asm__("%(nameB)s");
extern const char file%(a)s[] __asm__("%(file)s");
extern const char msgIllegal%(a)s[] __asm__("%(ifmt)s");
extern const char class%(a)s[] __asm__("%(cls)s");
extern const char msgNotProc%(a)s[] __asm__("%(notp)s");
""" % dict(ft, a=a, fmt=sym(ft["fmt"]), nameA=sym(ft["nameA"]), nameB=sym(ft["nameB"]), file=sym(ft["file"]), ifmt=sym(ft["ifmt"]),
           cls=sym(ft["cls"]), notp=sym(ft["notp"]))


def build(items, path):
    ft0 = feat[items[0]]
    body = HEAD + "/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */\n"
    body += '#include "CHBTrace.h"\n#include "CHBString.h"\n\n'
    body += 'void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");\nvoid hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");\n'
    body += 'extern const CHBTraceInfo traceTrigger __asm__("d_%s");\n\n' % ft0["trace"].zfill(8)
    body += "struct FSMSub {\n    char m_0[40];\n    int m_state;\n    int m_inAction;\n};\n\n"
    body += "class FSMBase {\npublic:\n"
    for a in items:
        body += '    void trigger%s() __asm__("FUN_%s");\n' % (a, a)
    ft0 = next((feat[a] for a in items if not feat[a]["zero"]), None)
    if ft0:
        body += '    int isInState(int s) __asm__("FUN_%s");\n    void transition(int p, int f, int t) __asm__("FUN_%s");\n' % (ft0["isin"].zfill(8), ft0["trn"].zfill(8))
    body += "\nprivate:\n    char m_0[124];\n    FSMSub m_sub;\n};\n\n"
    body += "".join(decls(a, feat[a]) for a in items) + "\n"
    body += "\n".join(emit(a, feat[a]).replace("FSM%s::" % a, "FSMBase::") for a in items)
    open(path, "w").write(body)


items = sorted(feat)
if items:
    build(items, "out/fs3_try.cc")
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check("out/fs3_try.cc", None, True)
    out = buf.getvalue()
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", out))
    if "rror" in out and not bad:
        print(out[:2500])
        sys.exit(1)
    good = [a for a in items if a not in bad]
    print("candidates", len(items), "matched", len(good), "differ", sorted(bad))
    if good:
        build(good, sys.argv[1])
