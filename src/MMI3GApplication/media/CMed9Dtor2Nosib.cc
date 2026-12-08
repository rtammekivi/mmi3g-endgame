/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

const char **getName() __asm__("FUN_0804d424");
extern const char vt087b1f80[] __asm__("d_0960be34");
extern const CHBTraceInfo trace087b1f80 __asm__("d_09cf9c08");
void a087b1f80(char *p, const CHBString &s) __asm__("FUN_0856f7fc");
void b087b1f80(char *p) __asm__("FUN_0902da4c");
void c087b1f80(char *p) __asm__("FUN_09029bf0");
void d087b1f80(char *p) __asm__("FUN_087b1e38");
void e087b1f80(char *p) __asm__("FUN_080753b4");
void f087b1f80(char *self) __asm__("FUN_087b1f80");
void f087b1e88(char *self) __asm__("FUN_087b1e88");
void del087b1f80(void *p) __asm__("FUN_0807e414");

void f087b1f80(char *self)
{
    char *p64 = self + 64;
    char *p36 = self + 36;
    char *p20 = self + 20;
    *(const char **)self = vt087b1f80;
    *(const char **)p20 = vt087b1f80 + 32;
    *(const char **)p36 = vt087b1f80 + 52;
    *(const char **)(self + 52) = vt087b1f80 + 96;
    *(const char **)p64 = vt087b1f80 + 120;
    {
        CHBTrace trace(&trace087b1f80);
        CHBString name(*getName());
        a087b1f80(p36, name);
    }
    b087b1f80(p64);
    c087b1f80(p36);
    d087b1f80(p20);
    e087b1f80(self);
}

void f087b1e88(char *self)
{
    char *p64 = self + 64;
    char *p36 = self + 36;
    char *p20 = self + 20;
    *(const char **)self = vt087b1f80;
    *(const char **)p20 = vt087b1f80 + 32;
    *(const char **)p36 = vt087b1f80 + 52;
    *(const char **)(self + 52) = vt087b1f80 + 96;
    *(const char **)p64 = vt087b1f80 + 120;
    {
        CHBTrace trace(&trace087b1f80);
        CHBString name(*getName());
        a087b1f80(p36, name);
    }
    b087b1f80(p64);
    c087b1f80(p36);
    d087b1f80(p20);
    e087b1f80(self);
    del087b1f80(self);
}
