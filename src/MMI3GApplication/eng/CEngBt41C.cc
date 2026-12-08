/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo i0892074c __asm__("d_09d04258");
extern const char sA0892074c[] __asm__("s_096ce838");
extern const char sB0892074c[] __asm__("s_096ce868");
extern const char sC0892074c[] __asm__("s_096ce898");
extern const char sD0892074c[] __asm__("s_096ce8b8");

void f0892074c(char *self, int *m) __asm__("FUN_0892074c");
void f0892074c(char *self, int *m)
{
    CHBTrace t(&i0892074c);
    switch (m[7]) {
    case (int)0x80000005: {
        char *s = self + 64;
        int v = *(int *)(s + 60);
        if (v == 1) {
            char *o = *(char **)(s + 52);
            register int k __asm__("r0") = 0xf8;
            int x = *(int *)(o + k);
            *(int *)(self + 60) = x;
            k += 124;
            int y = *(int *)(o + k);
            if (x == 2) {
                t.info(sA0892074c, y);
                char *p = *(char **)(self + 4);
                int l4;
                int l8;
                long long l12;
                int l20;
                char *vt = *(char **)p;
                (*(void (**)(char *, int *, long long *, int *, int *))(vt + 64 + 28))(p, (l8 = v, &l8), (l12 = 0x1e0002, &l12), (l20 = -(y == 0), l20 += 1, &l20), (l4 = 0, &l4));
            } else {
                t.info(sB0892074c);
                int l24;
                int l28;
                long long l32;
                int l40;
                char *p = *(char **)(self + 4);
                char *vt = *(char **)p;
                (*(void (**)(char *, int *, long long *, int *, int *))(vt + 64 + 28))(p, (l28 = v, &l28), (l32 = 0x1e0002, &l32), (l40 = 0, &l40), (l24 = 4, &l24));
            }
            *(int *)(s + 60) = 0;
        }
        break;
    }
    case (int)0x80000006: {
        char *o = *(char **)(self + 64 + 52);
        register int k __asm__("r0") = 0xf0;
        int x = *(int *)(o + k);
        *(int *)(self + 60) = x;
        k = 0x178;
        unsigned y = (unsigned short)*(short *)(o + k);
        if (x == 2) {
            t.info(sC0892074c, y);
            char *p = *(char **)(self + 4);
            int l44;
            int l48;
            long long l52;
            int l60;
            char *vt = *(char **)p;
            (*(void (**)(char *, int *, long long *, int *, int *))(vt + 64 + 28))(p, (l48 = 1, &l48), (l52 = 0x1e0003, &l52), (l60 = y, &l60), (l44 = 0, &l44));
        } else {
            t.info(sD0892074c);
            int l64;
            int l68;
            long long l72;
            int l80;
            char *p = *(char **)(self + 4);
            char *vt = *(char **)p;
            (*(void (**)(char *, int *, long long *, int *, int *))(vt + 64 + 28))(p, (l68 = 1, &l68), (l72 = 0x1e0003, &l72), (l80 = -1, &l80), (l64 = 4, &l64));
        }
        break;
    }
    default:
        return;
    }
}
