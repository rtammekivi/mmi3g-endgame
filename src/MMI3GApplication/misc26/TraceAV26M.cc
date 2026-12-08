/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti089b694c __asm__("d_09d08820");
extern const char f1_089b694c[] __asm__("s_09718370");
extern const char f2_089b694c[] __asm__("s_0971839c");
extern const char f3_089b694c[] __asm__("s_097183cc");
extern const char f4_089b694c[] __asm__("s_097183fc");
void g_089b694c(char *, int) __asm__("FUN_089b6820");
void f089b694c(char *self, int *a) __asm__("FUN_089b694c");

void f089b694c(char *self, int *a)
{
    CHBTrace t(&ti089b694c);
    switch (*a) {
    case 1:
        t.info(f1_089b694c);
        (*(void (**)(char *, int *))(*(char **)self + 40))(self, a);
        g_089b694c(self, 1);
        break;
    case 2:
        t.info(f2_089b694c);
        (*(void (**)(char *, int *))(*(char **)self + 40))(self, a);
        g_089b694c(self, 2);
        break;
    case 6: {
        t.info(f3_089b694c);
        int k = 40;
        int n = ((int *)self)[k] == 1 ? 1 : 2;
        (*(void (**)(char *, int *))(*(char **)self + 40))(self, a);
        g_089b694c(self, n);
        break;
    }
    default:
        t.info(f4_089b694c, *a);
    }
}
