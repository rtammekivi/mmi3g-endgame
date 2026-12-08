/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace8833478 __asm__("d_09cfd130");
extern const char m8833478a[] __asm__("s_09661694");
extern const char m8833478b[] __asm__("s_096616c8");
extern const char s8833478[] __asm__("s_09662854");
int name08825314(int o) __asm__("FUN_08825314");
int name08825140(const char *s, int a) __asm__("FUN_08825140");
void sleep08080784(int ms) __asm__("FUN_08080784");
int post088322ec(char *o, int *v) __asm__("FUN_088322ec");

void reply08833478(char *self, int a) __asm__("FUN_08833478");
void reply08833478(char *self, int a)
{
    CHBTrace t(&trace8833478);
    int l4, l8;
    char *sub = self + 64;
    int n = name08825314(*(int *)(sub + 12));
    t.info(m8833478a, n, name08825140(s8833478, a));
    if (a != 0x205) {
        char *h = *(char **)(sub + 12);
        register int k __asm__("r1") = 0x134;
        __asm__("" : "+r"(k));
        char *pr = *(char **)(h + k);
        if (pr) {
            register char *vt __asm__("r0") = *(char **)pr;
            k += 56;
            register int fn __asm__("r3") = *(int *)(vt + k);
            register int g __asm__("r1") = 0x588;
            register char *hh __asm__("r0") = h;
            ((void (*)(char *, int, int))fn)(pr, 5, *(int *)(hh + g));
        }
        char *g = *(char **)(sub + 12) + 0x57c;
        *(int *)(g + 12) = 0;
        *(int *)(g + 16) = -1;
    } else {
        sleep08080784(1000);
        t.info(m8833478b, name08825314(*(int *)(sub + 12)));
        char *q = self + 124;
        __asm__("" : "+r"(q));
        int z = *(int *)(q + 8);
        if (z) {
            l4 = 1;
            post088322ec(self + 20, &l4);
        } else {
            l8 = z;
            post088322ec(self + 20, &l8);
        }
    }
}
