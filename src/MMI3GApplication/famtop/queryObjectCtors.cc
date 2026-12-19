/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fcheck-new */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _Znwj=0x0807e738 */
#include "CHBTrace.h"
#include "CHBString.h"
extern const CHBTraceInfo trace8 __asm__("d_09d83528");
extern const CHBTraceInfo trace4 __asm__("d_09d83534");
extern char vt74c4[] __asm__("d_099e74c4");
extern char vt8a44[] __asm__("d_099e8a44");
extern const char s7de0[] __asm__("s_099e7de0");
extern const char s7e20[] __asm__("s_099e7e20");
void baseCtor(char *self) __asm__("FUN_089eab48");
void attach(char *self, void *d) __asm__("FUN_089eb700");
void f0922ca80(char *self, int b, void *d) __asm__("FUN_0922ca80");
void f0922ca80(char *self, int b, void *d)
{
    baseCtor(self);
    *(char **)self = vt8a44;
    *(int *)(self + 124 + 16) = 0;
    CHBTrace t(&trace4);
    if (d)
        attach(self, d);
}
void f09229590(char *self, int b, const char *c, void *d) __asm__("FUN_09229590");
void f09229590(char *self, int b, const char *c, void *d)
{
    baseCtor(self);
    *(char **)self = vt74c4;
    char *m = self + 124;
    *(int *)(m + 16) = 0;
    *(int *)(m + 20) = 0;
    CHBTrace t(&trace8);
    if (((c == 0) | (d == 0)) != 0)
        t.error(s7de0);
    else {
        attach(self, d);
        CHBString *s = new CHBString(c);
        *(CHBString **)(m + 16) = s;
        if (!s)
            t.error(s7e20);
    }
}
