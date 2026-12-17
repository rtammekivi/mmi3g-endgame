/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo trace0891c794 __asm__("d_09d03ff4");
extern const char m0891c794[] __asm__("s_096cbe14");
char *obj08754e54(void *p) __asm__("FUN_08754e54");
int level0809d03c(char *p) __asm__("FUN_0809d03c");

void f0891c794(char *self) __asm__("FUN_0891c794");
void f0891c794(char *self)
{
    CHBTrace trace(&trace0891c794);
    int *q = (int *)(self + 64);
    int v = (unsigned char)level0809d03c(obj08754e54(*(void **)(self + 56)) + 0x1a8) - 100;
    q[1] = v;
    trace.info(m0891c794, v);
}
