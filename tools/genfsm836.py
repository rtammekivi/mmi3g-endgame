#!/usr/bin/env python3
"""tools/genfsm836.py <out.cc> addr...: single-arm FSM trigger functions whose state and in-action flag sit in a
sub-object at this + 64 (state at sub + S, flag at sub + S + 4): trace, state assert, illegal-call check, run-once loop
with one check arm that either traces and calls an owner slot or calls a transition method, not-processed trace;
keeps the functions that match. ASM_DIR names the asm tree."""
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
extern const char name2@A@[] __asm__("s_@N2@");
extern const char file@A@[] __asm__("s_@FI@");
extern const char msgIllegal@A@[] __asm__("s_@MI@");
extern const char class@A@[] __asm__("s_@CL@");
extern const char msgNotProc@A@[] __asm__("s_@MN@");
extern const char msgFmt@A@[] __asm__("s_@MF@");
extern const char *const stateNames@A@[] __asm__("d_@TB@");
@EXTRA@
struct Sub@A@ {
    char m_p[@SO@];
    int m_state;
    int m_busy;
};

class T@A@ {
public:
    char m_0[@OW@];
    char *m_owner;
    char m_1[@PAD@];
    Sub@A@ m_sub;
    int check(int s) __asm__("FUN_@C@");
@TRDECL@    void trigger() __asm__("FUN_@A@");
};

void T@A@::trigger()
{
    CHBTrace trace(&trace@A@);
    trace.info(msgFmt@A@, name@A@);
    if (m_sub.m_state == @FS@) {
        hbAssertFailed(@L1@, file@A@);
    } else if (m_sub.m_busy) {
        CHBFormatString msg(msgIllegal@A@, class@A@, name2@A@);
        hbErrorMsg(@L2@, file@A@, msg.c_str());
    } else {
        bool done = false;
        do {
            m_sub.m_busy = 1;
            bool processed = true;
            if (check(@S@)) {
@ARM@            } else {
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

ARM1 = """                trace.info(msgAct@A@, sA@A@, sA@A@, sB@A@);
                (*(void (**)(char *))(*(char **)m_owner + @D@))(m_owner);
"""
EXTRA1 = """extern const char sA@A@[] __asm__("s_@SA@");
extern const char sB@A@[] __asm__("s_@SB@");
extern const char msgAct@A@[] __asm__("s_@MA@");
"""
ARM2 = "                trans(@T0@, @T1@, @T2@);\n"
TR2 = '    void trans(int a, int b, int c) __asm__("FUN_@TR@");\n'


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


def find(ins, pat):
    return [re.match(pat, t) for t in ins if re.match(pat, t)]


def build(a):
    try:
        return build1(a)
    except Exception:
        return None


def build1(a):
    ins, v = parse(a)
    z = lambda x: x.zfill(8)
    if ins[2:7] != ["mov r4,r9", "mov.l r10,@-r15", "mov r9,r8", "mov.l r11,@-r15", "add #64,r8"]:
        return None
    k = next(i for i, t in enumerate(ins) if re.match(r"mov #\d+,r5$", t))
    sm = re.match(r"mov #(\d+),r5$", ins[k]).group(1)
    so = int(find(ins, r"mov\.l @\((\d+),r8\),r0$")[0].group(1))
    bo = int(find(ins, r"mov\.l @\((\d+),r8\),r1$")[0].group(1))
    fs = find(ins, r"cmp/eq #(\d+),r0$")[0].group(1)
    if bo != so + 4:
        return None
    d = dict(A=a, N=z(v[5]), N2=z(v[10]), L1=str(int(v[7], 16)), L2=str(int(v[15], 16)), S=sm, TI=z(v[1]), FI=z(v[8]), MI=z(v[11]),
             CL=z(v[12]), MF=z(v[4]), FS=fs, C=z(v[18]), SO=str(so), OW="0", PAD="60", EXTRA="", TRDECL="")
    ow = find(ins, r"mov\.l @\((\d+),r9\),r4$")
    if ow:
        o = int(ow[0].group(1))
        disp = next(int(re.match(r"mov\.l @\((\d+),r1\),r1$", t).group(1)) for i, t in enumerate(ins)
                    if re.match(r"mov\.l @\((\d+),r1\),r1$", t) and ins[i - 1].startswith("mov.l @r4,r1"))
        d.update(OW=str(o), PAD=str(60 - o), D=str(disp), SA=z(v[20]), SB=z(v[19]), MA=z(v[21]), TB=z(v[23]), MN=z(v[24]),
                 ARM=ARM1)
        d["EXTRA"] = EXTRA1
    else:
        arm = ins[k + 5:k + 13]
        args = {}
        for t in arm:
            m = re.match(r"mov #(-?\d+),r([567])$", t)
            if m:
                args[int(m.group(2))] = m.group(1)
        if sorted(args) != [5, 6, 7]:
            return None
        d.update(T0=args[5], T1=args[6], T2=args[7], TR=z(v[19]), TB=z(v[21]), MN=z(v[22]), ARM=ARM2, TRDECL=TR2)
        d["OW"] = "0"
    t = BODY
    for _ in range(2):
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
