#!/usr/bin/env python3
"""tools/genfsm2arm.py <out.cc> addr...: two-arm FSM triggers (owner at +4, state word at +32, sub-object at +64 with state at +12 and in-action flag at +16): trace, state assert, illegal-call check, run-once loop with two check arms that each trace, run exit/owner slot 60/enter and store the new state, not-processed trace; keeps the functions that match. ASM_DIR names the asm tree."""
import contextlib
import io
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clscheck

ASM = os.environ.get("ASM_DIR", "out/build/MMI3GApplication/asm/seg0") + "/FUN_%s.S"
FLAGS = "/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */\n"
SYMS = "/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBFormatStringC1EPKcz=0x0806dd60 _ZN15CHBFormatStringD1Ev=0x0806da00 */\n"
HEAD = FLAGS + SYMS + """#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");

"""

BODY = """extern const CHBTraceInfo trace@A@ __asm__("d_@TI@");
extern const char name@A@[] __asm__("s_@N@");
extern const char file@A@[] __asm__("s_@FI@");
extern const char msgIllegal@A@[] __asm__("s_@MI@");
extern const char class@A@[] __asm__("s_@CL@");
extern const char msgNotProc@A@[] __asm__("s_@MN@");
extern const char msgFmt@A@[] __asm__("s_@MF@");
extern const char *const stateNames@A@[] __asm__("d_@TB@");
extern const char msgAct@A@[] __asm__("s_@MA@");
extern const char s1a@A@[] __asm__("s_@S1A@");
extern const char s1b@A@[] __asm__("s_@S1B@");
extern const char s1c@A@[] __asm__("s_@S1C@");
extern const char s2a@A@[] __asm__("s_@S2A@");
extern const char s2b@A@[] __asm__("s_@S2B@");
extern const char s2c@A@[] __asm__("s_@S2C@");

struct Sub@A@ {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T@A@ {
public:
    char m_0[4];
    char *m_owner;
    char m_1[@P1@];
    int m_st;
    char m_2[@P2@];
    Sub@A@ m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void leave(int s) __asm__("FUN_0841a27c");
    void enter(int s) __asm__("FUN_0841a058");
    void trigger() __asm__("FUN_@A@");
};

void T@A@::trigger()
{
    CHBTrace trace(&trace@A@);
    trace.info(msgFmt@A@, name@A@);
    if (m_sub.m_state == @FS@) {
        hbAssertFailed(@L1@, file@A@);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal@A@, class@A@, name@A@);
        hbErrorMsg(@L2@, file@A@, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(@C1@)) {
                trace.info(msgAct@A@, s1b@A@, s1c@A@, s1a@A@);
                leave(@C1@);
                (*(void (**)(char *))(*(char **)m_owner + @SL@))(m_owner);
                enter(@T1@);
                m_st = @T1@;
            } else if (check(@C2@)) {
                trace.info(msgAct@A@, s2b@A@, s2c@A@, s2a@A@);
                leave(@C2@);
                (*(void (**)(char *))(*(char **)m_owner + @SL@))(m_owner);
                enter(@T2@);
                m_st = @T2@;
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc@A@, stateNames@A@[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

"""


def parse(a):
    ins = []
    for l in open(ASM % a):
        m = re.match(r"\t\.short 0x[0-9a-f]+\t! [0-9a-f]+ (.*)", l)
        if m:
            ins.append(m.group(1))
    lits = [re.search(r"! ([0-9a-f]+)", t).group(1) for t in ins if re.match(r"mov\.[lw] 0x[0-9a-f]+,r\d+\s*!", t)]
    imm = [re.match(r"mov #(-?\d+),r(\d+)$", t).groups() for t in ins if re.match(r"mov #(-?\d+),r(\d+)$", t)]
    return ins, lits, imm


def build(a):
    try:
        ins, v, imm = parse(a)
        if len(ins) != 157 or len(v) != 37:
            return None
        z = lambda x: x.zfill(8)
        fs = re.search(r"cmp/eq #(\d+),r0", "\n".join(ins)).group(1)
        d = dict(A=a, N=z(v[5]), L1=str(int(v[7], 16)), L2=str(int(v[15], 16)), FI=z(v[8]), MI=z(v[11]), CL=z(v[12]), MF=z(v[4]),
                 TI=z(v[1]), FS=fs, MA=z(v[22]), TB=z(v[32]), MN=z(v[33]),
                 S1A=z(v[19]), S1B=z(v[20]), S1C=z(v[21]), S2A=z(v[25]), S2B=z(v[26]), S2C=z(v[27]),
                 C1=imm[1][0], T1=imm[4][0], C2=imm[6][0], T2=imm[8][0])
        if imm[3][0] != d["C1"] or imm[5][0] != d["T1"] or imm[7][0] != d["C2"] or imm[9][0] != d["T2"]:
            return None
        sl = re.search(r"mov\.l @r4,r1\nmov\.l @\((\d+),r1\),r1", "\n".join(ins)).group(1)
        po = int(re.search(r"mov\.l r1,@\((\d+),r8\)", "\n".join(ins[60:])).group(1))
        d.update(SL=sl, P1=str(po - 8), P2=str(64 - po - 4))
        t = BODY
        for k, x in d.items():
            t = t.replace("@%s@" % k, str(x))
        return t
    except Exception:
        return None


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
