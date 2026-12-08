/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

int name08825314(int o) __asm__("FUN_08825314");

extern const CHBTraceInfo trace88336ec __asm__("d_09cfd190");
extern const char mA[] __asm__("s_0966176c");
extern const char mB[] __asm__("s_09661790");
extern const char mC[] __asm__("s_096617bc");

typedef int (*Fn4)(char *, int, int, int);

void reply088336ec(char *self, int *a) __asm__("FUN_088336ec");
void reply088336ec(char *self, int *a)
{
    CHBTrace t(&trace88336ec);
    if (t.isEnabled(64))
        t.debug(mA, name08825314(*(int *)(self + 64 + 12)));
    switch (*a) {
    case 0: {
        char *sub = self + 64;
        char *h = *(char **)(sub + 12);
        register int k __asm__("r1") = 0x134;
        register char *h0 __asm__("r0") = h;
        char *pr = *(char **)(h0 + k);
        if (pr) {
            register char *vt __asm__("r0") = *(char **)pr;
            k += 16;
            Fn4 fn = (Fn4)*(int *)(vt + k);
            char *q = self + 124;
            register int g __asm__("r1") = 0x588;
            register char *h1 __asm__("r0") = h;
            fn(pr, *(int *)(q + 12), 1, *(int *)(h1 + g));
        }
        break;
    }
    case 6: {
        if (t.isEnabled(64))
            t.debug(mB, name08825314(*(int *)(self + 64 + 12)));
        char *sub = self + 64;
        char *h = *(char **)(sub + 12);
        register int k __asm__("r1") = 0x134;
        register char *h0 __asm__("r0") = h;
        char *pr = *(char **)(h0 + k);
        if (pr) {
            register char *vt __asm__("r0") = *(char **)pr;
            k += 16;
            Fn4 fn = (Fn4)*(int *)(vt + k);
            char *q = self + 124;
            register int g __asm__("r1") = 0x588;
            register char *h1 __asm__("r0") = h;
            fn(pr, *(int *)(q + 12), 10, *(int *)(h1 + g));
        }
        break;
    }
    default: {
        if (t.isEnabled(64))
            t.debug(mC, name08825314(*(int *)(self + 64 + 12)), *a);
        char *sub = self + 64;
        char *h = *(char **)(sub + 12);
        register int k __asm__("r1") = 0x134;
        register char *h0 __asm__("r0") = h;
        char *pr = *(char **)(h0 + k);
        if (pr) {
            register char *vt __asm__("r0") = *(char **)pr;
            k += 16;
            Fn4 fn = (Fn4)*(int *)(vt + k);
            char *q = self + 124;
            register int g __asm__("r1") = 0x588;
            register char *h1 __asm__("r0") = h;
            fn(pr, *(int *)(q + 12), 9, *(int *)(h1 + g));
        }
        break;
    }
    }
    char *sub = self + 64;
    char *g = *(char **)(sub + 12) + 0x57c;
    *(int *)(g + 12) = 0;
    *(int *)(g + 16) = -1;
    __asm__("" : : "r"(self));
}
