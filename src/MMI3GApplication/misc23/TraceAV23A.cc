/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo ti08430358[] __asm__("d_09cdbf2c");
extern char s08430358[] __asm__("d_09513f30");
void g08430358(char *, int) __asm__("FUN_0842bd88");
void f08430358(char *self, int a) __asm__("FUN_08430358");

void f08430358(char *self, int a)
{
    CHBTrace t(ti08430358);
    t.info(s08430358);
    int k = 32;
    if (((int *)self)[k])
        g08430358(self + 0x380, a);
    else {
        char *o = self + 0x9c;
        char *vt = *(char **)o;
        int x = 1;
        int y = 1;
        (*(void (**)(char *, int *, int *))(vt + 24))(o, &x, &y);
    }
}
