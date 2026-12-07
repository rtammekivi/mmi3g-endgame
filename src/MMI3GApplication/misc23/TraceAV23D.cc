/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti[] __asm__("d_09cdc24c");
extern char s1[] __asm__("d_0951a038");
int g(char *) __asm__("FUN_0809d03c");
void f0843db1c(char *self) __asm__("FUN_0843db1c");

void f0843db1c(char *self)
{
    CHBTrace t(ti);
    t.info(s1, *(unsigned short *)(self + 20));
    if (*(char **)(self + 64)) {
        if (g(*(char **)(self + 60) + 0x1d8)) {
            unsigned char v = g(*(char **)(self + 60) + 0x1f0);
            char *p = *(char **)(self + 64);
            (*(void (**)(char *, unsigned, unsigned, unsigned))(*(char **)p + 52))(p, *(unsigned short *)(self + 20) >> 8, (unsigned char)*(unsigned short *)(self + 20), v);
            unsigned char w = g(*(char **)(self + 60) + 0x1f0);
            p = *(char **)(self + 64);
            (*(void (**)(char *, unsigned, unsigned))(*(char **)p + 16))(p, *(unsigned short *)(self + 20), w);
        }
    }
}
