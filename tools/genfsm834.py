#!/usr/bin/env python3
"""tools/genfsm834.py <out.cc> addr...: single-arm FSM trigger functions of the class around FUN_0834da80 (state at
this + 72, in-action flag at this + 76, stub at this + 32): trace, state assert, illegal-call check, run-once loop with
one isInState arm that traces and calls a stub slot, not-processed trace; keeps the functions that match."""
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

struct FsmSub834 {
    char m_0[8];
    int m_state;
    int m_inAction;
};

struct FsmStub834 {
};

typedef void (*FsmStubFn834)(FsmStub834 *, const int &);

class Fsm834 {
public:
    int isInState(int s) __asm__("FUN_0834da80");
    char m_0[32];
    FsmStub834 *m_stub;
    char m_36[28];
    FsmSub834 m_sub;
};

extern const char file834[] __asm__("s_09490d08");
extern const char msgIllegal834[] __asm__("s_09490d84");
extern const char class834[] __asm__("s_09490db8");
extern const char msgNotProc834[] __asm__("s_09490df4");
extern const char msgAct834[] __asm__("s_09490dcc");
extern const char msgFmt834[] __asm__("s_09490e60");
extern const char *const stateNames834[] __asm__("d_094914a8");

"""

BODY = """extern const CHBTraceInfo trace@A@ __asm__("d_09cd8e70");
extern const char name@A@[] __asm__("s_@N@");
extern const char sA@A@[] __asm__("s_@SA@");
extern const char sB@A@[] __asm__("s_@SB@");

class T@A@ : public Fsm834 {
public:
    void trigger() __asm__("FUN_@A@");
};

void T@A@::trigger()
{
    CHBTrace trace(&trace@A@);
    trace.info(msgFmt834, name@A@);
    if (m_sub.m_state == 8) {
        hbAssertFailed(@L1@, file834);
    } else if (m_sub.m_inAction) {
        CHBFormatString msg(msgIllegal834, class834, name@A@);
        hbErrorMsg(@L2@, file834, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_inAction = 1;
            bool processed = true;
            if (isInState(@S@)) {
                trace.info(msgAct834, sA@A@, sA@A@, sB@A@);
                char *vt = *(char **)m_stub + @V@;
                (*(FsmStubFn834 *)(vt + @D@))(m_stub, 1);
            } else {
                processed = false;
            }
            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc834, stateNames834[m_sub.m_state]);
            m_sub.m_inAction = 0;
            done = true;
        } while (!done);
    }
}

"""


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
    return ins, lits


def build(a):
    try:
        ins, v = parse(a)
    except OSError:
        return None
    if len(ins) != 121 or len(v) != 29:
        return None
    st = next((re.match(r"mov #(\d+),r5$", t) for t in ins if re.match(r"mov #\d+,r5$", t) and "r5" in t), None)
    sti = [i for i, t in enumerate(ins) if t == "mov #%s,r5" % st.group(1)] if st else []
    vadd = next((int(m.group(1)) for t in ins for m in [re.match(r"add #(\d+),r1$", t)] if m and int(m.group(1)) in (64, 124)), None)
    disp = None
    for i, t in enumerate(ins):
        m = re.match(r"mov\.l @\((\d+),r1\),r1$", t)
        if m and i > 0 and ins[i - 1].startswith("add #"):
            disp = int(m.group(1))
    if st is None or vadd is None or disp is None:
        return None
    d = dict(A=a, N=v[5].zfill(8), SA=v[20].zfill(8), SB=v[19].zfill(8), L1=str(int(v[7], 16)), L2=str(int(v[15], 16)),
             S=st.group(1), V=str(vadd), D=str(disp))
    t = BODY
    for k, x in d.items():
        t = t.replace("@%s@" % k, x)
    return t


def main():
    out = sys.argv[1]
    items = [(a, build(a)) for a in sys.argv[2:]]
    items = [(a, b) for a, b in items if b]
    open(out, "w").write(HEAD + "".join(b for a, b in items))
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
