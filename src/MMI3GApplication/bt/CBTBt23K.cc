/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo i0897de48 __asm__("d_09d06110");
extern const char t0[] __asm__("s_096f5314");
extern const char t1[] __asm__("s_096f5450");
extern const char t2[] __asm__("s_096f5370");
extern const char t3[] __asm__("s_096f53e0");
extern const char t4[] __asm__("s_096f54bc");
extern const char t5[] __asm__("s_096f5530");
extern const char t6[] __asm__("s_096f55a0");
extern const char t7[] __asm__("s_096f560c");
extern const char t8[] __asm__("s_096f5670");

int f0897de48(int, unsigned sel) __asm__("FUN_0897de48");
int f0897de48(int, unsigned sel)
{
    CHBTrace trace(&i0897de48);
    switch (sel) {
    case 0:
        trace.info(t0);
        return 0;
    case 2:
        trace.info(t2);
        return 2;
    case 3:
        trace.info(t3);
        return 7;
    case 1:
        trace.info(t1);
        return 4;
    case 4:
        trace.info(t4);
        return 4;
    case 5:
        trace.info(t5);
        return 4;
    case 6:
        trace.info(t6);
        return 4;
    case 7:
        trace.info(t7);
        return 0;
    default:
        trace.error(t8);
        return 4;
    }
}
