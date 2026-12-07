/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti08364308 __asm__("d_09cd90f4");
extern const char sw08364308[] __asm__("s_094940a4");
void g08356abc(char *o, int *a, int *b) __asm__("FUN_08356abc");
void f08364308(char *self, unsigned char *p) __asm__("FUN_08364308");

void f08364308(char *self, unsigned char *p)
{
    CHBTrace trace(&ti08364308);
    int l[4];
    l[1] = *p & 1;
    char *o = *(char **)(self + 0x27c);
    l[0] = *(int *)(o + 0xe8);
    g08356abc(o + 0x78c, &l[0], &l[1]);
    l[3] = (*p >> 1) & 1;
    o = *(char **)(self + 0x27c);
    if (*(int *)(o + 0xf8)) {
        l[2] = *(int *)(o + 0xec);
        g08356abc(o + 0x764, &l[2], &l[3]);
    } else if (l[3])
        trace.warning(sw08364308);
}
