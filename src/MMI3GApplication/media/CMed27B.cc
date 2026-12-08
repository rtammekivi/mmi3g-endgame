/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace087aa92c __asm__("d_09cf9918");
extern const char s087aa92cA[] __asm__("s_09606d80");
extern const char s087aa92cB[] __asm__("s_09606d88");
extern const char s087aa92cC[] __asm__("s_09606d90");
extern const char s087aa92cD[] __asm__("s_09606dcc");
extern const char s087aa92cE[] __asm__("s_09606de0");
extern const char s087aa92cF[] __asm__("s_09606e54");

struct Cls087aa92c {
    void f(void *a, int *p) __asm__("FUN_087aa92c");
    void clear() __asm__("FUN_087aa8f4");
    void h(int a, int b) __asm__("FUN_087d2414");
    int k(int v) __asm__("FUN_087d4db8");
};

void Cls087aa92c::f(void *a, int *p)
{
    CHBTrace trace(&trace087aa92c);
    char *self = (char *)this;
    char *s = self + 0x1fc;
    if (a != *(void **)(s + 44) && a != *(void **)(s + 36) && a != *(void **)(s + 40))
        return;
    __asm__ volatile("");
    s = self + 0x1fc;
    if (a == *(void **)(s + 44)) {
        trace.info(s087aa92cC, *(int *)(self + 0xf8) ? s087aa92cA : s087aa92cB);
        if (*(int *)(self + 0xf8)) {
            char *o = *(char **)(self + 52);
            ((void (**)(char *))(*(char **)o + 64))[11](o);
        }
        return;
    }
    if (a == *(void **)(s + 36) || a == *(void **)(s + 40))
        *(int *)(s + 16) = 0;
    if (*p) {
        trace.warning(s087aa92cD);
        return;
    }
    s = self + 0x1fc;
    if (a == *(void **)(s + 36) || a == *(void **)(s + 40)) {
        trace.info(s087aa92cE, *(int *)(self + 0xf8) ? s087aa92cA : s087aa92cB,
                   *(int *)(self + 0x204) ? s087aa92cA : s087aa92cB, *(int *)(self + 0x168) ? s087aa92cA : s087aa92cB);
        if (*(int *)(self + 0xf8)) {
            if (*(int *)(self + 0x168) == 0 && a == *(void **)(self + 0x220)) {
                trace.info(s087aa92cF);
                h(-1, 0);
            }
            char *o = *(char **)(self + 52);
            ((void (**)(char *, int))(*(char **)o + 64))[2](o, 0xc0000006);
            o = *(char **)(self + 52);
            ((void (**)(char *, int))(*(char **)o + 64))[2](o, 0xc0000005);
            o = *(char **)(self + 52);
            int r = ((int (**)(char *))(*(char **)o + 64))[14](o);
            k(r);
        }
        clear();
        return;
    }
}
