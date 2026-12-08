/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo tiC[] __asm__("d_09cdbf5c");
extern char sC[] __asm__("d_09513894");
int gC(char *, char **, unsigned char *, unsigned char *) __asm__("FUN_0842a3a0");
typedef void (*VC)(char *, unsigned char *, unsigned char *, const int &, const int &);
void fC(char *self, char **a, unsigned char *b, unsigned char *c) __asm__("FUN_0842f124");

void fC(char *self, char **a, unsigned char *b, unsigned char *c)
{
    CHBTrace t(tiC);
    t.info(sC, *b, *c, *a + 17);
    char *o = self + 20;
    int k = 27;
    if (((int *)o)[k]) {
        if (gC(self + 0x380, a, b, c))
            (*(VC *)(*(char **)o + 120))(o, b, c, 0, 0);
        else
            (*(VC *)(*(char **)o + 120))(o, b, c, 2, 3);
    } else
        (*(VC *)(*(char **)(self + 20) + 120))(o, b, c, 2, 2);
}
