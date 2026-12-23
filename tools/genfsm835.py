#!/usr/bin/env python3
"""tools/genfsm835.py <out.cc> addr...: single-arm FSM trigger functions of the class around FUN_08354dd4 (state at
this + 24, in-action flag at this + 28, owner at this + 4): trace, state assert, illegal-call check, run-once loop with
one check arm that traces and calls an owner slot, not-processed trace; keeps the functions that match."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

ASM = os.environ.get("ASM_DIR", "out/build-hnav/MMI3GApplication/asm/seg0") + "/FUN_%s.S"
FLAGS = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
SYMS = "/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */\n"
HEAD = FLAGS + SYMS + """#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

"""

BODY = """extern const CHBTraceInfo trace@A@ __asm__("d_@TI@");
extern const char name@A@[] __asm__("s_@N@");
extern const char sA@A@[] __asm__("s_@SA@");
extern const char sB@A@[] __asm__("s_@SB@");
extern const char file@A@[] __asm__("s_@FI@");
extern const char msgIllegal@A@[] __asm__("s_@MI@");
extern const char class@A@[] __asm__("s_@CL@");
extern const char msgNotProc@A@[] __asm__("s_@MN@");
extern const char msgAct@A@[] __asm__("s_@MA@");
extern const char msgFmt@A@[] __asm__("s_@MF@");
extern const char *const stateNames@A@[] __asm__("d_@TB@");

class T@A@ {
public:
    char m_0[@OW@];
    char *m_owner;
    char m_pad[@PAD@];
    int m_state;
    int m_busy;
    int check(int s) __asm__("FUN_@C@");
    void trigger() __asm__("FUN_@A@");
};

void T@A@::trigger()
{
    CHBTrace trace(&trace@A@);
    trace.info(msgFmt@A@, name@A@);
    if (m_state == @FS@) {
        hbAssertFailed(@L1@, file@A@);
    } else if (m_busy) {
        CHBFormatString msg(msgIllegal@A@, class@A@, name@A@);
        hbErrorMsg(@L2@, file@A@, msg.c_str());
    } else {
        bool done = false;
        do {
            m_busy = 1;
            bool processed = true;
            if (check(@S@)) {
                trace.info(msgAct@A@, sA@A@, sA@A@, sB@A@);
                (*(void (**)(char *))(*(char **)m_owner + @D@))(m_owner);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc@A@, stateNames@A@[m_state]);
            m_busy = 0;
            done = true;
        } while (!done);
    }
}

"""


BODY2 = BODY.replace("""                trace.info(msgAct@A@, sA@A@, sA@A@, sB@A@);
                (*(void (**)(char *))(*(char **)m_owner + @D@))(m_owner);
""", """                trans(@T0@, @T1@, @T2@);
""").replace("""    char m_0[@OW@];
    char *m_owner;
    char m_pad[@PAD@];
""", """    char m_pad[@PAD@];
""").replace("""    int check(int s)""", """    void trans(int a, int b, int c) __asm__("FUN_@TR@");
    int check(int s)""").replace("""extern const char sA@A@[] __asm__("s_@SA@");
extern const char sB@A@[] __asm__("s_@SB@");
""", "").replace("extern const char msgAct@A@[] __asm__(\"s_@MA@\");\n", "")


BODY3 = BODY.replace("void trigger() __asm__", "void trigger(int p) __asm__").replace("::trigger()", "::trigger(int p)").replace(
    "(*(void (**)(char *))(*(char **)m_owner + @D@))(m_owner);", "(*(void (**)(char *, int))(*(char **)m_owner + @D@))(m_owner, p);")


def parse(a):
    ins = []
    lits = []
    for l in open(ASM % a):
        m = re.match(r"\t\.short 0x[0-9a-f]+\t! [0-9a-f]+ (.*)", l)
        if not m:
            continue
        t = m.group(1)
        ins.append(t)
        mm = re.match(r"mov\.[lw] 0x[0-9a-f]+,r\d+\s*! ([0-9a-f]+)", t)
        if mm:
            lits.append(mm.group(1))
        m4 = re.match(r"mov #(\d+),r4$", t)
        if m4:
            lits.insert(max(len(lits) - 1, 0), "%x" % int(m4.group(1)))
    return ins, lits


def build(a):
    try:
        return build1(a)
    except Exception:
        return None


def build1(a):
    try:
        ins, v = parse(a)
    except OSError:
        return None
    z = lambda x: x.zfill(8)
    st = next((re.match(r"mov #(\d+),r5$", t) for t in ins if re.match(r"mov #\d+,r5$", t)), None)
    if st is None:
        return None
    rx = lambda pat, reg: [re.match(pat, t) for t in ins if re.match(pat, t)]
    so = int(rx(r"mov\.l @\((\d+),r8\),r0$", 0)[0].group(1))
    fs = rx(r"cmp/eq #(\d+),r0$", 0)[0].group(1)
    bo = int(rx(r"mov\.l @\((\d+),r8\),r1$", 0)[0].group(1))
    if bo != so + 4:
        return None
    base = dict(A=a, N=z(v[5]), L1=str(int(v[7], 16)), L2=str(int(v[15], 16)), S=st.group(1), TI=z(v[1]), FI=z(v[8]),
                MI=z(v[11]), CL=z(v[12]), MF=z(v[4]), FS=fs, C=z(v[18]))
    ow = rx(r"mov\.l @\((\d+),r8\),r4$", 0)
    if len(ins) == 112 and ins[4] == "mov r5,r10" and ow:
        ow = int(ow[0].group(1))
        disp = next(int(re.match(r"mov\.l @\((\d+),r1\),r1$", t).group(1)) for i, t in enumerate(ins)
                    if re.match(r"mov\.l @\((\d+),r1\),r1$", t) and ins[i - 1].startswith("mov.l @r4,r1"))
        d = dict(base, SA=z(v[20]), SB=z(v[19]), MN=z(v[24]), MA=z(v[21]), TB=z(v[23]), D=str(disp), OW=str(ow),
                 PAD=str(so - ow - 4))
        t = BODY3
    elif len(ins) == 108 and len(v) == 28 and ow:
        ow = int(ow[0].group(1))
        if ow >= so:
            return None
        disp = next(int(re.match(r"mov\.l @\((\d+),r1\),r1$", t).group(1)) for i, t in enumerate(ins)
                    if re.match(r"mov\.l @\((\d+),r1\),r1$", t) and ins[i - 1].startswith("mov.l @r4,r1"))
        d = dict(base, SA=z(v[20]), SB=z(v[19]), MN=z(v[24]), MA=z(v[21]), TB=z(v[23]), D=str(disp), OW=str(ow),
                 PAD=str(so - ow - 4))
        t = BODY
    elif len(v) in (24, 25, 26) and not ow:
        ts = [int(re.match(r"mov #(-?\d+),r(\d)$", t).group(1)) for t in ins if re.match(r"mov #(-?\d+),r[567]$", t)]
        k = next(i for i, t in enumerate(ins) if t == "mov #%s,r5" % st.group(1))
        arm = ins[k + 5:k + 13]
        mm = [re.match(r"mov #(-?\d+),r([567])$", t) for t in arm]
        args = {int(m.group(2)): m.group(1) for m in mm if m}
        if sorted(args) != [5, 6, 7]:
            return None
        d = dict(base, MN=z(v[22]), TB=z(v[21]), TR=z(v[19]), PAD=str(so), T0=args[5], T1=args[6], T2=args[7])
        t = BODY2
    else:
        return None
    for kk, x in d.items():
        t = t.replace("@%s@" % kk, str(x))
    return t


def main():
    out = sys.argv[1]
    items = [(a, build(a)) for a in sys.argv[2:]]
    items = [(a, b) for a, b in items if b]
    open(out, "w").write(HEAD + "".join(b for a, b in items))
    if os.environ.get("KEEPBAD"):
        return
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check(out, None, True)
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", buf.getvalue()))
    good = [(a, b) for a, b in items if a not in bad]
    open(out, "w").write(HEAD + "".join(b for a, b in good))
    print("kept", len(good), "of", len(items), "dropped", sorted(bad))
    if not good:
        print(buf.getvalue()[:1500])


if __name__ == "__main__":
    main()
