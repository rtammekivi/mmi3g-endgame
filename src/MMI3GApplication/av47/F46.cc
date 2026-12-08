/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:         _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
#include "CHBTrace.h"
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
extern const CHBTraceInfo ti08676318 __asm__("d_09ce42bc");
extern const char info08676318[] __asm__("d_09ce3c30");
int f08676318(char *self) __asm__("FUN_08676318");
int f08676318(char *self)
{
    CHBTrace t(&ti08676318);
    G g(info08676318);
    return *(int *)(self + 532);
}

extern const CHBTraceInfo ti086763d4 __asm__("d_09ce42a4");
extern const char info086763d4[] __asm__("d_09ce3c30");
int f086763d4(char *self) __asm__("FUN_086763d4");
int f086763d4(char *self)
{
    CHBTrace t(&ti086763d4);
    G g(info086763d4);
    return *(int *)(self + 576);
}

extern const CHBTraceInfo ti08676508 __asm__("d_09ce428c");
extern const char info08676508[] __asm__("d_09ce3c30");
int f08676508(char *self) __asm__("FUN_08676508");
int f08676508(char *self)
{
    CHBTrace t(&ti08676508);
    G g(info08676508);
    return *(int *)(self + 580);
}

extern const CHBTraceInfo ti08676564 __asm__("d_09ce41e4");
extern const char info08676564[] __asm__("d_09ce3c30");
int f08676564(char *self) __asm__("FUN_08676564");
int f08676564(char *self)
{
    CHBTrace t(&ti08676564);
    G g(info08676564);
    return *(int *)(self + 484);
}

extern const CHBTraceInfo ti086767ac __asm__("d_09ce40c4");
extern const char info086767ac[] __asm__("d_09ce3c30");
int f086767ac(char *self) __asm__("FUN_086767ac");
int f086767ac(char *self)
{
    CHBTrace t(&ti086767ac);
    G g(info086767ac);
    return *(int *)(self + 548);
}

extern const CHBTraceInfo ti08676878 __asm__("d_09ce40b8");
extern const char info08676878[] __asm__("d_09ce3c30");
int f08676878(char *self) __asm__("FUN_08676878");
int f08676878(char *self)
{
    CHBTrace t(&ti08676878);
    G g(info08676878);
    return *(int *)(self + 572);
}

extern const CHBTraceInfo ti08676994 __asm__("d_09ce407c");
extern const char info08676994[] __asm__("d_09ce3c30");
int f08676994(char *self) __asm__("FUN_08676994");
int f08676994(char *self)
{
    CHBTrace t(&ti08676994);
    G g(info08676994);
    return *(int *)(self + 556);
}

extern const CHBTraceInfo ti08676a8c __asm__("d_09ce3df4");
extern const char info08676a8c[] __asm__("d_09ce3c30");
int f08676a8c(char *self) __asm__("FUN_08676a8c");
int f08676a8c(char *self)
{
    CHBTrace t(&ti08676a8c);
    G g(info08676a8c);
    return *(int *)(self + 348);
}
