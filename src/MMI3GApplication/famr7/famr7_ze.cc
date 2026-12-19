/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
extern const CHBTraceInfo ti08fac5f8 __asm__("d_09d78128");
extern const char m108fac5f8[] __asm__("s_09951024");
int f08fac5f8(unsigned *p) __asm__("FUN_08fac5f8");
int f08fac5f8(unsigned *p)
{
    int r = 0;
    switch (*p) {
    case 0:
        r = 0;
        break;
    case 1:
        r = 1;
        break;
    case 2:
        r = 2;
        break;
    case 3:
        r = 3;
        break;
    default: {
        CHBTrace t(&ti08fac5f8);
        t.info(m108fac5f8, *p);
    }
    }
    return r;
}

extern const CHBTraceInfo ti08facc58 __asm__("d_09d78128");
extern const char m108facc58[] __asm__("s_09951578");
int f08facc58(unsigned *p) __asm__("FUN_08facc58");
int f08facc58(unsigned *p)
{
    int r = 0;
    switch (*p) {
    case 0:
        r = 0;
        break;
    case 1:
        r = 1;
        break;
    case 2:
        r = 2;
        break;
    case 3:
        r = 3;
        break;
    default: {
        CHBTrace t(&ti08facc58);
        t.info(m108facc58, *p);
    }
    }
    return r;
}
