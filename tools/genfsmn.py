#!/usr/bin/env python3
"""tools/genfsmn.py <out.cc> addr...: FSM triggers with an owner pointer, a state-change word and a sub-object at this + 64 (state at sub + 12, in-action flag at sub + 16): trace, state assert, illegal-call check, run-once loop with N check arms that each trace and call an owner slot, optionally between exit and enter calls with a state store; not-processed trace; keeps the functions that match. ASM_DIR names the asm tree."""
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
extern const char file@A@[] __asm__("s_@FI@");
extern const char msgIllegal@A@[] __asm__("s_@MI@");
extern const char class@A@[] __asm__("s_@CL@");
extern const char msgNotProc@A@[] __asm__("s_@MN@");
extern const char msgFmt@A@[] __asm__("s_@MF@");
extern const char *const stateNames@A@[] __asm__("d_@TB@");
extern const char msgAct@A@[] __asm__("s_@MA@");
@STRS@
struct Sub@A@ {
    char m_p[12];
    int m_state;
    int m_busy;
};

class T@A@ {
public:
@FIELDS@    Sub@A@ m_sub;
    int check(int s) __asm__("FUN_0841a240");
    void leave(int s) __asm__("FUN_0841a27c");
    void enter(int s) __asm__("FUN_0841a058");
    void trigger(@PD@) __asm__("FUN_@A@");
};

void T@A@::trigger(@PD@)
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
@ARMS@            if (trace.isEnabled(8) && !processed)
                trace.info(msgNotProc@A@, stateNames@A@[m_sub.m_state]);
            m_sub.m_busy = 0;
            done = true;
        } while (!done);
    }
}

"""

CHECK, LEAVE, ENTER, INFO = "0841a240", "0841a27c", "0841a058", "08079ddc"


def parse(a):
    ins = []
    for l in open(ASM % a):
        m = re.match(r"\t\.short 0x[0-9a-f]+\t! [0-9a-f]+ (.*)", l)
        if m:
            ins.append(m.group(1))
    return ins


def events(ins):
    th = re.match(r"mov r4,r(\d+)$", next(t for t in ins if t.startswith("mov r4,r"))).group(1)
    reg = {}
    ev = []
    imm5 = None
    stk = None
    for i, t in enumerate(ins):
        m = re.match(r"mov\.[lw] 0x[0-9a-f]+,r(\d+)\s*! ([0-9a-f]+)", t)
        if m:
            reg[int(m.group(1))] = m.group(2).zfill(8)
            continue
        if t == "mov.l r1,@r15":
            stk = reg.get(1)
        m = re.match(r"mov #(-?\d+),r5$", t)
        if m:
            imm5 = int(m.group(1))
        m = re.match(r"mov\.l @\((\d+),r1\),r1$", t)
        if m and ins[i - 1] in ("mov.l @r4,r1", "add #64,r1"):
            ev.append(("slot", int(m.group(1)) + (64 if ins[i - 1] == "add #64,r1" else 0)))
            reg[1] = None
        m = re.match(r"mov\.l r1,@\((\d+),r%s\)$" % th, t)
        if m:
            mm = re.match(r"mov #(-?\d+),r1$", ins[i - 2])
            ev.append(("store", int(m.group(1)), int(mm.group(1)) if mm else None))
        m = re.match(r"mov\.l @\((\d+),r%s\),r4$" % th, t)
        if m:
            ev.append(("owner", int(m.group(1))))
        m = re.match(r"jsr @r(\d+)$", t)
        if m:
            c = reg.get(int(m.group(1)))
            mm = re.match(r"mov #(-?\d+),r5$", ins[i + 1])
            v5 = int(mm.group(1)) if mm else imm5
            if c in (CHECK, LEAVE, ENTER):
                ev.append((c, v5))
            elif c == INFO:
                if ins[i + 1] == "mov.l r1,@r15":
                    stk = reg.get(1)
                if ins[i + 1] == "mov r6,r7":
                    reg[7] = reg.get(6)
                ev.append(("info", reg.get(5), reg.get(6), reg.get(7), stk))
    return ev


def build(a):
    ins = parse(a)
    x = "\n".join(ins)
    if not (x.startswith("mov.l r8,@-r15\nmov r4,r8\nmov.l r9,@-r15") or x.startswith("mov.l r8,@-r15\nmov.l r9,@-r15\nmov r4,r9")):
        return None
    ev = events(ins)
    v = [re.search(r"! ([0-9a-f]+)", t).group(1) for t in ins if re.match(r"mov\.[lw] 0x[0-9a-f]+,r\d+\s*!", t)]
    z = lambda s: s.zfill(8)
    ci = [i for i, e in enumerate(ev) if e[0] == CHECK]
    if not ci:
        return None
    arms = []
    owner = None
    for n, s in enumerate(ci):
        e = ev[s:ci[n + 1] if n + 1 < len(ci) else len(ev)]
        arm = dict(c=ev[s][1], leave=None, enter=None, slot=None, store=None, info=None)
        for q in e[1:]:
            if q[0] == "info" and arm["info"] is None:
                arm["info"] = q
            elif q[0] == LEAVE:
                arm["leave"] = q[1]
            elif q[0] == ENTER:
                arm["enter"] = q[1]
            elif q[0] == "slot":
                arm["slot"] = q[1]
            elif q[0] == "store":
                arm["store"] = q[1:]
            elif q[0] == "owner":
                owner = q[1]
        if arm["info"] is None or arm["slot"] is None or owner is None:
            return None
        if (arm["leave"] is None) != (arm["enter"] is None):
            return None
        if arm["enter"] is not None and (arm["store"] is None or arm["store"][1] != arm["enter"]):
            return None
        if arm["leave"] is not None and arm["leave"] != arm["c"]:
            return None
        arms.append(arm)
    st = {arm["store"][0] for arm in arms if arm["store"]}
    if len(st) > 1:
        return None
    sp = st.pop() if st else None
    par = any(re.match(r"mov r5,r\d+$", t) for t in ins[:10])
    pd, pt, pa = ("int a", ", int", ", a") if par else ("", "", "")
    fs = re.search(r"cmp/eq #(\d+),r0", x).group(1)
    strs = ""
    armtxt = ""
    for n, arm in enumerate(arms):
        _, f5, s1, s2, sk = arm["info"]
        for nm, val in (("a", sk), ("b", s1), ("c", s2)):
            strs += 'extern const char s%d%s@A@[] __asm__("s_%s");\n' % (n, nm, val)
        kw = "if" if n == 0 else "} else if"
        armtxt += "            %s (check(%d)) {\n" % (kw, arm["c"])
        armtxt += "                trace.info(msgAct@A@, s%db@A@, s%dc@A@, s%da@A@);\n" % (n, n, n)
        if arm["leave"] is not None:
            armtxt += "                leave(%d);\n" % arm["c"]
        armtxt += "                (*(void (**)(char *%s))(*(char **)m_owner + %d))(m_owner%s);\n" % (pt, arm["slot"], pa)
        if arm["enter"] is not None:
            armtxt += "                enter(%d);\n                m_st = %d;\n" % (arm["enter"], arm["enter"])
    armtxt += "            } else {\n                processed = false;\n            }\n"
    items = [(owner, "char *m_owner;", 4)]
    if sp is not None:
        items.append((sp, "int m_st;", 4))
    items.sort()
    fields = ""
    pos = 0
    for off, decl, sz in items:
        if off < pos:
            return None
        if off > pos:
            fields += "    char m_p%d[%d];\n" % (pos, off - pos)
        fields += "    " + decl + "\n"
        pos = off + sz
    if pos < 64:
        fields += "    char m_p%d[%d];\n" % (pos, 64 - pos)
    d = dict(A=a, TI=z(v[1]), N=z(v[5]), FI=z(v[8]), MI=z(v[11]), CL=z(v[12]), MF=z(v[4]), L1=str(int(v[7], 16)), L2=str(int(v[15], 16)),
             MA=z(arms[0]["info"][1]), FS=fs, TB=z(v[-5]), MN=z(v[-4]), STRS=strs, PD=pd, FIELDS=fields, ARMS=armtxt)
    t = BODY
    for _ in range(3):
        for k, val in d.items():
            t = t.replace("@%s@" % k, str(val))
    return t


def main():
    out = sys.argv[1]
    items = []
    for a in sys.argv[2:]:
        try:
            b = build(a)
        except Exception:
            if os.environ.get("DEBUG"):
                raise
            b = None
        if b:
            items.append((a, b))
    open(out, "w").write(HEAD + "".join(b for a, b in items))
    if os.environ.get("KEEPBAD"):
        return
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        clscheck.check(out, None, True)
    bad = set(re.findall(r"differs: FUN_([0-9a-f]{8})", buf.getvalue()))
    good = [(a, b) for a, b in items if a not in bad]
    open(out, "w").write(HEAD + "".join(b for a, b in good))
    print("built", len(items), "kept", len(good), "dropped", sorted(bad), "unbuilt", sorted(set(sys.argv[2:]) - {a for a, _ in items}))
    if not good:
        print(buf.getvalue()[:1500])


if __name__ == "__main__":
    main()
