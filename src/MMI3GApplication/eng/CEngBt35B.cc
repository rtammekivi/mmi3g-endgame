/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo i0891e0bc __asm__("d_09d0418c");
extern const char sA0891e0bc[] __asm__("s_096cd454");
extern const char sB0891e0bc[] __asm__("s_096cd490");
extern const char sC0891e0bc[] __asm__("s_096cd4a4");
extern const char sD0891e0bc[] __asm__("s_096cd4ac");
extern const char sE0891e0bc[] __asm__("s_096cd4fc");
extern const char sF0891e0bc[] __asm__("s_096cd510");
extern const char sG0891e0bc[] __asm__("s_096cd528");
extern const char sH0891e0bc[] __asm__("s_096cd534");
char *g0891e0bc(char *) __asm__("FUN_08754e90");
int h0891e0bc(int, int) __asm__("FUN_08c5ae20");

void f0891e0bc(char *self, long long *a) __asm__("FUN_0891e0bc");
void f0891e0bc(char *self, long long *a)
{
    CHBTrace t(&i0891e0bc);
    t.info(sA0891e0bc, *a);
    switch (*a) {
    case 38:
    {
        if (*(int *)(self + 48)) {
            t.info(sB0891e0bc);
            unsigned char *b = (unsigned char *)(self + 44);
            if (!*b) {
                t.info(sC0891e0bc);
                h0891e0bc((int)g0891e0bc(*(char **)(self + 40)), 1);
            }
            *b |= 4;
        } else {
            t.warning(sD0891e0bc);
            char *p = *(char **)(self + 36);
            char *vt = *(char **)p;
            int l12 = 3;
            int l8;
            (*(void (**)(char *, int *, long long *, const CHBString &, int *))(vt + 64 + 44))(p, &l12, a, CHBString(sE0891e0bc), (l8 = 6, &l8));
        }
        break;
    }
    case 39:
    {
        if (*(int *)(self + 48)) {
            t.info(sF0891e0bc);
            unsigned char *b = (unsigned char *)(self + 44);
            if (!*b) {
                t.info(sC0891e0bc);
                h0891e0bc((int)g0891e0bc(*(char **)(self + 40)), 1);
            }
            *b |= 8;
        } else {
            t.warning(sD0891e0bc);
            char *p = *(char **)(self + 36);
            char *vt = *(char **)p;
            int l20 = 3;
            int l16;
            (*(void (**)(char *, int *, long long *, const CHBString &, int *))(vt + 64 + 44))(p, &l20, a, CHBString(sE0891e0bc), (l16 = 6, &l16));
        }
        break;
    }
    default:
    {
        CHBString s(sG0891e0bc);
        t.info(sH0891e0bc);
        char *p = *(char **)(self + 36);
        char *vt = *(char **)p;
        int l28 = 3;
        int l24 = 2;
        (*(void (**)(char *, int *, long long *, CHBString *, int *))(vt + 64 + 44))(p, &l28, a, &s, &l24);
    }
    }
}
