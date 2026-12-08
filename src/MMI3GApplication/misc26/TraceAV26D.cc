/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti0860d3f4 __asm__("d_09ce3138");
extern const char fd0860d3f4[] __asm__("s_095a5f90");
void g1_0860d3f4(char *, int *) __asm__("FUN_086302cc");
char *g2_0860d3f4() __asm__("FUN_08681224");
int g3_0860d3f4(char *) __asm__("FUN_08674a6c");
void g4_0860d3f4(char *, int) __asm__("FUN_0867becc");
int g5_0860d3f4(char *) __asm__("FUN_0867bf0c");
int g6_0860d3f4(char *) __asm__("FUN_0860d210");
void g7_0860d3f4(char *, int) __asm__("FUN_0868a1e4");
void f0860d3f4(char *self, int *a) __asm__("FUN_0860d3f4");

void f0860d3f4(char *self, int *a)
{
    CHBTrace t(&ti0860d3f4);
    g1_0860d3f4(self + 40, a);
    char *o = g2_0860d3f4();
    if (g3_0860d3f4(o) == 1)
        g4_0860d3f4(o, *a);
    else if (t.isEnabled(64)) {
        int x = g5_0860d3f4(o);
        t.debug(fd0860d3f4, x, g6_0860d3f4(self));
    }
    if (*(int *)(self + 0x73c) == 0)
        *(int *)(self + 0x738) = *a;
    if (*(int *)(self + 0x63c) && *a)
        g7_0860d3f4(o + 0xa8, 1);
}
