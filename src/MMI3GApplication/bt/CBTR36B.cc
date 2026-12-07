/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace098f468 __asm__("d_09d06e7c");
extern const char mA[] __asm__("s_09700928");
extern const char mB[] __asm__("s_0970097c");
extern const char mC[] __asm__("s_097009d8");
extern const char mD[] __asm__("s_09700a14");
void act098f468(char *o) __asm__("FUN_092269dc");
void act2098f468(char *o) __asm__("FUN_09226688");

void f098f468(char *self, int *a, int b) __asm__("FUN_0898f468");
static inline int eqv(int v, int c)
{
    int r = v == c;
    __asm__("" : "+r"(r));
    return r;
}

void f098f468(char *self, int *a, int b)
{
    CHBTrace t(&trace098f468);
    if (*a != 0) {
        char *i = *(char **)(self + 44);
        int o = 0x4bc;
        register int k __asm__("r0") = 0x224;
        __asm__("" : "+r"(o), "+r"(k));
        char *sub = *(char **)(i + o + 56);
        *(int *)(sub + k) = 63;
        k -= 4;
        int st = *(int *)(*(char **)(*(char **)(self + 44) + o + 56) + k);
        if (st == 2) {
            t.info(mA);
            act098f468(*(char **)(*(char **)(self + 44) + o + 56));
        } else {
            int g = (unsigned)(st - 3) <= 2;
            int h = st == 7;
            if (g | h || (eqv(st, 12) | eqv(st, 13))) {
                t.info(mB, st);
                act098f468(*(char **)(*(char **)(self + 44) + o + 56));
            } else {
                t.info(mC);
            }
        }
    } else {
        char *i = *(char **)(self + 44);
        int o = 0x4bc;
        register int k __asm__("r0") = 0x224;
        __asm__("" : "+r"(o), "+r"(k));
        char *sub = *(char **)(i + o + 56);
        *(int *)(sub + k) = b;
        t.info(mD, b);
        char *i2 = *(char **)(self + 44);
        register int k2 __asm__("r0") = 0x218;
        register char *s2 __asm__("r4") = *(char **)(i2 + o + 56);
        if (*(int *)(s2 + k2) == 1) {
            if (b == 3) {
                act2098f468(s2);
                goto tail;
            }
        }
        {
            register int k3 __asm__("r0") = 0x4f4;
            act098f468(*(char **)(i2 + k3));
        }
    tail:
        {
            register int k4 __asm__("r0") = 0x4f4;
            char *z = *(char **)(*(char **)(self + 44) + k4) + 0x1fc;
            __asm__("" : "+r"(z));
            *(int *)(z + 28) = 0;
        }
    }
}
