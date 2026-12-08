/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti083677ec __asm__("d_09cd9180");
extern const char fi083677ec[] __asm__("s_09495ba0");
extern const char fw083677ec[] __asm__("s_09495450");
extern const char fe083677ec[] __asm__("s_09495bdc");
int g1083677ec(int, int, int *) __asm__("FUN_08381d78");
void g2083677ec(char *, int *, int *, int) __asm__("FUN_0838124c");
void f083677ec(char *self, int a, int b, int c) __asm__("FUN_083677ec");

void f083677ec(char *self, int a, int b, int c)
{
    CHBTrace t(&ti083677ec);
    t.info(fi083677ec);
    int v = -1;
    if (g1083677ec(a, b, &v)) {
        char *o = self + 0x17c;
        if (*(int *)(o + 24) == 1) {
            if (*(char **)(o + 28)) {
                int w = 13;
                g2083677ec(*(char **)(o + 28), &v, &w, c);
            }
        } else
            t.warning(fw083677ec);
    } else
        t.error(fe083677ec);
}
