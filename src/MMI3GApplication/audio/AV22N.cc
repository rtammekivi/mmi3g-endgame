/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t0836774c __asm__("d_09cd9180");
extern const char sa0836774c[] __asm__("s_09495b64");
extern const char sb0836774c[] __asm__("s_09495450");
int g0836774c(int a, int b, int *v) __asm__("FUN_08381d78");
void h0836774c(char *p, int *v, int *w) __asm__("FUN_08381120");
void f0836774c(char *self, int a, int b) __asm__("FUN_0836774c");
void f0836774c(char *self, int a, int b)
{
    CHBTrace trace(&t0836774c);
    trace.info(sa0836774c);
    int v = -1;
    int w;
    if (g0836774c(a, b, &v)) {
        char *o = self + 0x17c;
        if (*(int *)(o + 24) == 1) {
            char *p = *(char **)(o + 28);
            if (p) {
                w = 13;
                h0836774c(p, &v, &w);
            }
        } else
            trace.warning(sb0836774c);
    }
}
