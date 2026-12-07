/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9X0891e3b8C1Ev=0x0835cd10 _ZN9X0891e3b8D1Ev=0x0835cd58 */
#include "CHBTrace.h"

struct X0891e3b8 {
    int m[4];
    X0891e3b8() __asm__("FUN_0835cd10");
    ~X0891e3b8() __asm__("FUN_0835cd58");
};
extern const CHBTraceInfo i0891e3b8 __asm__("d_09d041a4");
extern const char sA0891e3b8[] __asm__("s_096cd638");
extern const char sB0891e3b8[] __asm__("s_096cd674");
extern const char sC0891e3b8[] __asm__("s_096cd4a4");
extern const char sD0891e3b8[] __asm__("s_096cd684");
extern const char sE0891e3b8[] __asm__("s_096cd6d4");
int g0891e3b8(char *) __asm__("FUN_08754e90");
int h0891e3b8(int, int) __asm__("FUN_08c5ae20");

void f0891e3b8(char *self, long long *a) __asm__("FUN_0891e3b8");
void f0891e3b8(char *self, long long *a)
{
    CHBTrace t(&i0891e3b8);
    t.info(sA0891e3b8, *a);
    if ((unsigned long long)(*a - 32) <= 1) {
        int x = *(int *)(self + 48);
        if (x) {
            t.info(sB0891e3b8);
            unsigned char *b = (unsigned char *)(self + 44);
            if (!*b) {
                t.info(sC0891e3b8);
                h0891e3b8(g0891e3b8(*(char **)(self + 40)), 1);
            }
            if (*a == 32)
                *b |= 1;
            else
                *b |= 2;
        } else {
            t.warning(sD0891e3b8);
            char *p = *(char **)(self + 36);
            char *vt = *(char **)p;
            int l24 = 3;
            int l20 = 6;
            int l28 = x;
            (*(void (**)(char *, int *, long long *, int *, int *))(vt + 64 + 28))(p, &l24, a, &l28, &l20);
        }
    } else {
        X0891e3b8 xx;
        t.info(sE0891e3b8, *a);
        char *p = *(char **)(self + 36);
        char *vt = *(char **)p;
        int l36 = 3;
        int l32 = 2;
        (*(void (**)(char *, int *, long long *, X0891e3b8 *, int *))(vt + 64 + 36))(p, &l36, a, &xx, &l32);
    }
}
