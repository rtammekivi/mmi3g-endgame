/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1ERKS_=0x08078b38 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

char *g0864c454(char *) __asm__("FUN_08609c86");
int s0864c454(const char *, const char *) __asm__("FUN_0804bcd4");
int f0864c454(char *, char *b, char *c) __asm__("FUN_0864c454");
int f0864c454(char *, char *b, char *c)
{
    char *x = g0864c454(c);
    return s0864c454(x, g0864c454(b));
}

unsigned l0863bae4(char *) __asm__("FUN_08609b70");
int a0863bae4(char *, int) __asm__("FUN_08609e48");
int f0863bae4(char *self) __asm__("FUN_0863bae4");
int f0863bae4(char *self)
{
    int r = 0;
    if (l0863bae4(self) > 4) {
        if (a0863bae4(self, 2) == 95)
            r = 1;
    }
    return r;
}

extern const CHBTraceInfo ti0863a854 __asm__("d_09ce352c");
CHBString f0863a854(char *self) __asm__("FUN_0863a854");
CHBString f0863a854(char *self)
{
    CHBTrace t(&ti0863a854);
    return *(CHBString *)(self + 116);
}

extern const CHBTraceInfo ti086690b8 __asm__("d_09ce38b8");
int g086690b8(char *) __asm__("FUN_08689f24");
int f086690b8(char *self) __asm__("FUN_086690b8");
int f086690b8(char *self)
{
    char *p = self + 124;
    CHBTrace t(&ti086690b8);
    return g086690b8(*(char **)(p + 16) + 168);
}

extern const CHBTraceInfo ti0863aabc __asm__("d_09ce3520");
int a0863aabc() __asm__("FUN_08681224");
int b0863aabc(int) __asm__("FUN_0867bfc4");
int f0863aabc() __asm__("FUN_0863aabc");
int f0863aabc()
{
    CHBTrace t(&ti0863aabc);
    return b0863aabc(a0863aabc());
}
