/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo t08775f34 __asm__("d_09cf7d20");
extern const char m08775f34[] __asm__("s_095e947c");
extern char k08775f34 __asm__("d_09cf7f90");
int call08775f34(void *o, void *p, const int &a, void *b, int c) __asm__("FUN_0852c044");

int f08775f34(char *self) __asm__("FUN_08775f34");
int f08775f34(char *self)
{
    CHBTrace trace(&t08775f34);
    char *p = self + 0x1a7c;
    int v = *(int *)(p + 60);
    if (v == 0) {
        trace.info(m08775f34);
        *(int *)(p + 60) = 1;
        call08775f34(*(void **)(self + 0x334), self + 0x270, 1, &k08775f34, v);
        return 0;
    }
    return 1;
}
