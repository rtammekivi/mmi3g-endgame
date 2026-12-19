/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBString.h"
extern const char fmt083356d4[] __asm__("s_0948a640");
CHBString f083356d4(const int *p) __asm__("FUN_083356d4");
CHBString f083356d4(const int *p)
{
    CHBString s;
    s.format(fmt083356d4, p[0], p[1], p[2], p[3]);
    return s;
}

extern const char fmt08339810[] __asm__("s_0948b044");
CHBString f08339810(const int *p) __asm__("FUN_08339810");
CHBString f08339810(const int *p)
{
    CHBString s;
    s.format(fmt08339810, p[0], p[1], p[2], p[3]);
    return s;
}

extern const char fmt085cc484[] __asm__("s_0958af34");
CHBString f085cc484(const int *p) __asm__("FUN_085cc484");
CHBString f085cc484(const int *p)
{
    CHBString s;
    s.format(fmt085cc484, p[0], p[1], p[2], p[3]);
    return s;
}

extern const char fmt085cc4f8[] __asm__("s_0958af48");
CHBString f085cc4f8(const int *p) __asm__("FUN_085cc4f8");
CHBString f085cc4f8(const int *p)
{
    CHBString s;
    s.format(fmt085cc4f8, p[0], p[1], p[2], p[3]);
    return s;
}
