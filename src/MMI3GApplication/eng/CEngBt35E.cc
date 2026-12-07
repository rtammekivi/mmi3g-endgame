/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9X0891aa8cC1Ev=0x0835cd10 _ZN9X0891aa8cD1Ev=0x0835cd58 */
#include "CHBTrace.h"

struct X0891aa8c {
    int m[4];
    X0891aa8c() __asm__("FUN_0835cd10");
    ~X0891aa8c() __asm__("FUN_0835cd58");
};
extern const CHBTraceInfo i0891aa8c __asm__("d_09d03ef8");
extern const char sA0891aa8c[] __asm__("s_096cab98");
extern const char sB0891aa8c[] __asm__("s_096ca7d4");
extern const char sC0891aa8c[] __asm__("s_096ca7f0");
extern const char sD0891aa8c[] __asm__("s_096ca800");
extern const char sE0891aa8c[] __asm__("s_096ca814");
extern const char sF0891aa8c[] __asm__("s_096ca824");
extern const char sG0891aa8c[] __asm__("s_096cabd4");
extern const char sH0891aa8c[] __asm__("s_096ca87c");
extern const char sI0891aa8c[] __asm__("s_096ca890");
void g0891aa8c(X0891aa8c *, signed char *) __asm__("FUN_0832bf24");
void h0891aa8c(X0891aa8c *, int *) __asm__("FUN_09078fa0");
void k0891aa8c(X0891aa8c *) __asm__("FUN_09078e58");
char *m0891aa8c(char *) __asm__("FUN_08754e04");
int n0891aa8c(int, int) __asm__("FUN_08c5ae20");

void f0891aa8c(char *self, long long *a) __asm__("FUN_0891aa8c");
void f0891aa8c(char *self, long long *a)
{
    CHBTrace t(&i0891aa8c);
    t.info(sA0891aa8c, *a);
    switch (*a) {
    case 1:
    case 16: {
        t.info(sB0891aa8c);
        char *q1 = *(char **)(self + 60);
        register int k1 __asm__("r0") = 0xbc;
        if (*(int *)(q1 + k1) == 2) {
            t.info(sC0891aa8c);
            char *q2 = *(char **)(self + 60);
            register int k2 __asm__("r0") = 0x80;
            if (*(int *)(q2 + k2)) {
                t.info(sD0891aa8c);
                X0891aa8c x;
                signed char c;
                int v;
                if (*a == 16) {
                    c = -1;
                    g0891aa8c(&x, &c);
                } else {
                    v = -1;
                    h0891aa8c(&x, &v);
                    k0891aa8c(&x);
                }
                char *p = *(char **)(self + 52);
                char *vt = *(char **)p;
                int l32 = 3;
                int l28 = 6;
                (*(void (**)(char *, int *, long long *, X0891aa8c *, int *))(vt + 64 + 36))(p, &l32, a, &x, &l28);
            } else {
                int r = *(int *)(self + 64 + 4);
                if (r) {
                    t.info(sE0891aa8c);
                    unsigned char *b = (unsigned char *)(self + 65);
                    if (!*b) {
                        t.info(sF0891aa8c);
                        n0891aa8c((int)m0891aa8c(*(char **)(self + 56)), 1);
                    }
                    if (*a == 16)
                        *b |= 2;
                    else
                        *b |= 1;
                } else {
                    t.warning(sG0891aa8c);
                    char *p = *(char **)(self + 52);
                    char *vt = *(char **)p;
                    int l40 = 3;
                    int l36 = 6;
                    int l44 = r;
                    (*(void (**)(char *, int *, long long *, int *, int *))(vt + 64 + 28))(p, &l40, a, &l44, &l36);
                }
            }
        } else {
            t.info(sH0891aa8c);
            X0891aa8c x;
            char *p = *(char **)(self + 52);
            char *vt = *(char **)p;
            int l52 = 3;
            int l48 = 4;
            (*(void (**)(char *, int *, long long *, X0891aa8c *, int *))(vt + 64 + 36))(p, &l52, a, &x, &l48);
        }
        break;
    }
    default: {
        X0891aa8c x;
        t.info(sI0891aa8c);
        char *p = *(char **)(self + 52);
        char *vt = *(char **)p;
        int l60 = 3;
        int l56 = 2;
        (*(void (**)(char *, int *, long long *, X0891aa8c *, int *))(vt + 64 + 36))(p, &l60, a, &x, &l56);
    }
    }
}
