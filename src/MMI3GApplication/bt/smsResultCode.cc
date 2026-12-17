/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0898fc60 __asm__("d_09d06c3c");
extern const char m1_0898fc60[] __asm__("s_09700d60");
extern const char m2_0898fc60[] __asm__("s_09700dc0");
extern const char m3_0898fc60[] __asm__("s_09700e20");
extern const char m4_0898fc60[] __asm__("s_09700e74");
extern const char m5_0898fc60[] __asm__("s_09700a50");

struct St0898fc60 {
    int m_0;
    int m_4;
};

int f0898fc60(char *self, const int *code) __asm__("FUN_0898fc60");
int f0898fc60(char *self, const int *code)
{
    CHBTrace trace(&trace0898fc60);
    int r;
    switch (*code) {
    case 0x205:
        trace.info(m1_0898fc60);
        r = 6;
        break;
    case 0x204:
        trace.info(m2_0898fc60);
        r = 6;
        break;
    case 0x201:
        trace.info(m3_0898fc60);
        r = 0;
        break;
    default:
        trace.error(m4_0898fc60, *code);
        r = 4;
        break;
    }
    St0898fc60 *st = (St0898fc60 *)(*(char **)(self + 44) + 108);
    __asm__("" : "+r"(st));
    if (st->m_4 == 3)
        if (r) {
            trace.info(m5_0898fc60, r);
            r = 2;
        }
    return r;
}
