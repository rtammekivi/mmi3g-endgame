/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9Y089249e0C1EPc=0x085f8598 _ZN9Y089249e0D1Ev=0x085f7dc8 */
#include "CHBTrace.h"

struct Y089249e0 {
    int m[5];
    Y089249e0(char *) __asm__("FUN_085f8598");
    ~Y089249e0() __asm__("FUN_085f7dc8");
};
extern const CHBTraceInfo i089249e0 __asm__("d_09d04384");
extern const char sA089249e0[] __asm__("s_096d12f8");
extern const char sB089249e0[] __asm__("s_096d0f6c");
extern const char sC089249e0[] __asm__("s_096d1330");
extern const char sD089249e0[] __asm__("s_096d1398");
extern const char sE089249e0[] __asm__("s_096d13fc");
extern const char sF089249e0[] __asm__("s_096d1450");
int g089249e0(char *, Y089249e0 *, int) __asm__("FUN_089242f4");

void f089249e0(char *self, long long *a) __asm__("FUN_089249e0");
void f089249e0(char *self, long long *a)
{
    CHBTrace t(&i089249e0);
    t.info(sA089249e0, *a);
    int l28 = -1;
    ((int *)self)[16] = 4;
    switch (*a) {
    case 0x190005: {
        char *o = *(char **)(self + 64 + 52) + 124;
        *(int *)(self + 60) = *(int *)(o + 20);
        Y089249e0 y(o - 4);
        int v = *(int *)(self + 60);
        if (v == 0) {
            ((int *)self)[16] = 6;
            t.info(sB089249e0);
        } else if (v == 2) {
            int r = g089249e0(self, &y, 1);
            switch (r) {
            case 0:
                l28 = r;
                goto doneA;
            case 1:
                l28 = r;
            doneA:
                ((int *)self)[16] = 0;
                break;
            default:
                ((int *)self)[16] = 0;
            }
        }
        break;
    }
    case 0x190006: {
        char *o = *(char **)(self + 64 + 52) + 124;
        *(int *)(self + 60) = *(int *)(o + 20);
        Y089249e0 y(o - 4);
        int v = *(int *)(self + 60);
        if (v == 0) {
            ((int *)self)[16] = 6;
            t.info(sB089249e0);
        } else if (v == 2) {
            int r = g089249e0(self, &y, 2);
            switch (r) {
            case 0:
                l28 = r;
                goto doneB;
            case 1:
                l28 = r;
            doneB:
                ((int *)self)[16] = 0;
                break;
            default:
                ((int *)self)[16] = 0;
            }
        }
        break;
    }
    default:
        ((int *)self)[16] = 2;
    }
    switch (*(int *)(self + 64)) {
    case 4:
        t.info(sC089249e0, *a, l28);
        break;
    case 6:
        t.info(sD089249e0, *a, l28);
        break;
    case 0:
        t.info(sE089249e0, *a, l28);
        break;
    default:
        t.info(sF089249e0, *a);
    }
    char *p = *(char **)(self + 4);
    char *vt = *(char **)p;
    int l24 = 1;
    (*(void (**)(char *, int *, long long *, int *, char *))(vt + 64 + 28))(p, &l24, a, &l28, self + 64);
}
