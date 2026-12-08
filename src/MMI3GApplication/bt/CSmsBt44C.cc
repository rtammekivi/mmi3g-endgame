/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0898d634 __asm__("d_09d06be8");
extern const char m1_0898d634[] __asm__("s_096fec78");
extern const char m2_0898d634[] __asm__("s_096fecbc");
extern const char m3_0898d634[] __asm__("s_096fed0c");
extern const char m4_0898d634[] __asm__("s_096fed54");
extern const char m5_0898d634[] __asm__("s_096fed98");
extern const char m6_0898d634[] __asm__("s_096fedcc");
extern const char m7_0898d634[] __asm__("s_096fee14");
extern const char m8_0898d634[] __asm__("s_096fee50");

void ok44C(void *o) __asm__("FUN_09226b04");
void fin44C(void *o) __asm__("FUN_09225f4c");
void clr44C(void *o, int v) __asm__("FUN_08993868");
void snd44C(void *o, int *l, int *m) __asm__("FUN_0913bda8");

typedef void (*Vc44C)(void *, int *);

void f0898d634(char *self, unsigned *k2, unsigned *k1) __asm__("FUN_0898d634");
void f0898d634(char *self, unsigned *k2, unsigned *k1)
{
    register unsigned *p2 __asm__("r8") = k2;
    register unsigned *p1 __asm__("r9") = k1;
    CHBTrace trace(&trace0898d634);
    char *s44 = *(char **)(self + 44);
    if (*(int *)(s44 + 0x1b0) == 2) {
        trace.info(m1_0898d634);
        return;
    }
    if (*p1 <= 1) {
        trace.info(m2_0898d634);
        char *s44b = *(char **)(self + 44);
        ok44C(*(void **)(s44b + 0x4f4));
        return;
    }
    switch (*p2) {
    case 0:
        trace.info(m3_0898d634, *p2);
        break;
    case 2:
        trace.info(m3_0898d634, *p2);
        break;
    case 3: {
        int a;
        int one = 1;
        trace.info(m4_0898d634, *p2);
        char *q = *(char **)(self + 44);
        int k = 0x4bc;
        char *vp = *(char **)q;
        a = one;
        ((Vc44C) * (int *)(vp + 20))(q, &a);
        char *w = *(char **)(*(char **)(self + 44) + k + 56);
        *(int *)(w + 0x234) = one;
        trace.info(m5_0898d634);
        fin44C(*(void **)(*(char **)(self + 44) + 0x4bc + 56));
        break;
    }
    case 4:
    case 5:
    case 6: {
        int a;
        int one = 1;
        trace.info(m6_0898d634, *p2);
        char *q = *(char **)(self + 44);
        int k = 0x4bc;
        char *vp = *(char **)q;
        a = one;
        ((Vc44C) * (int *)(vp + 20))(q, &a);
        char *w = *(char **)(*(char **)(self + 44) + k + 56);
        *(int *)(w + 0x234) = one;
        trace.info(m5_0898d634);
        ok44C(*(void **)(*(char **)(self + 44) + 0x4bc + 56));
        break;
    }
    case 1: {
        int a;
        int b;
        int c;
        register int z __asm__("r8");
        trace.info(m7_0898d634, *p2);
        z = 0;
        int k = 0x4bc;
        clr44C(*(char **)(self + 44) + 0x3fc, 0);
        char *q = *(char **)(self + 44);
        char *vp = *(char **)q;
        a = z;
        ((Vc44C) * (int *)(vp + 20))(q, &a);
        *(int *)(*(char **)(*(char **)(self + 44) + k + 56) + 0x1fc + 56) = z;
        trace.info(m8_0898d634);
        char *r = *(char **)(self + 44);
        snd44C(*(void **)(r + 0x5d4), (b = 1, &b), (c = z, &c));
        fin44C(*(void **)(*(char **)(self + 44) + k + 56));
        break;
    }
    }
}
