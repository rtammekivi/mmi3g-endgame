#!/usr/bin/env python3
"""tools/gensatrace.py <out.cc> addr...: the 374-instruction SA event handlers (trace, lock check, a switch on the
message type 0x200-0x205 with trace calls, a virtual call or a lock-protected post), read from the generated asm."""
import os
import re
import sys

ASM = os.environ.get("ASM_DIR", "out/build-hnav/MMI3GApplication/asm/seg0") + "/FUN_%s.S"

HEAD = """/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
void unlockStatus(char *lock) __asm__("FUN_086fb854");
extern char saLock __asm__("d_09cf5e04");

struct SaObj {
    char m_pad[0x118];
    int m_118;
};

struct SaHdr {
    int m_a;
    int m_type;
};

struct SaMsg {
    char m_pad[20];
    SaHdr m_hdr;
    int m_arg;
};

struct SaBase {
    int name() __asm__("FUN_086fcfd8");
    int value(int a) __asm__("FUN_086fd0ec");
    int other(int a) __asm__("FUN_086fd0d4");
    SaObj *obj() __asm__("FUN_086fd076");
    int post(int code, CHBString *s, int v) __asm__("FUN_086fe5dc");
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11(int a);
};
"""

BODY = """
extern const CHBTraceInfo t@A@ __asm__("d_@T@");
extern const char file@A@[] __asm__("s_@F@");
@EXT@
struct S@A@ : SaBase {
    void f(SaMsg *p) __asm__("FUN_@A@");
};

void S@A@::f(SaMsg *p)
{
    CHBTrace trace(&t@A@);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m@A@_1, name());
        if (obj()->m_118)
            hbErrorMsg(@L1@, file@A@, m@A@_2);
        else {
            trace.info(m@A@_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m@A@_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m@A@_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m@A@_6, n, value(arg));
        int ok;
        {
            CHBString s(m@A@_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(@L2@, file@A@);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m@A@_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m@A@_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m@A@_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m@A@_11, n, value(arg));
        int ok;
        {
            CHBString s(m@A@_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(@L3@, file@A@);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m@A@_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m@A@_14, n, value(arg));
        int ok;
        {
            CHBString s(m@A@_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(@L4@, file@A@);
    } else {
        int n = name();
        trace.error(m@A@_16, n, value(arg));
    }
}
"""

STR = [7, 13, 15, 22, 27, 33, 35, 45, 50, 55, 61, 63, 73, 80, 82, 89]
LINE = [11, 39, 67, 86]


def lits(addr):
    out = []
    for l in open(ASM % addr):
        mm = re.match(r"\t\.short 0x[0-9a-f]+\t! [0-9a-f]+ mov\.[lw] 0x[0-9a-f]+,r\d+\s*! ([0-9a-f]+)", l)
        if mm:
            out.append(mm.group(1))
    return out


def gen(addr):
    v = lits(addr)
    if len(v) != 91:
        return None
    t = BODY
    ext = "".join('extern const char m%s_%d[] __asm__("s_%s");\n' % (addr, i + 1, v[k].zfill(8)) for i, k in enumerate(STR))
    t = t.replace("@EXT@", ext).replace("@A@", addr).replace("@T@", v[1].zfill(8)).replace("@F@", v[12].zfill(8))
    for i, k in enumerate(LINE):
        t = t.replace("@L%d@" % (i + 1), str(int(v[k], 16)))
    return t


def main():
    out = sys.argv[1]
    txt = HEAD
    for a in sys.argv[2:]:
        g = gen(a)
        if g:
            txt += g
    open(out, "w").write(txt)


if __name__ == "__main__":
    main()
