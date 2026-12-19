/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBString.h"
extern const char fmt080fa910[] __asm__("s_093e7bb0");
CHBString f080fa910(const char *p) __asm__("FUN_080fa910");
CHBString f080fa910(const char *p)
{
    CHBString s;
    s.format(fmt080fa910, *(int *)(p + 20));
    return s;
}

extern const char fmt080fac28[] __asm__("s_093e7c0c");
CHBString f080fac28(const char *p) __asm__("FUN_080fac28");
CHBString f080fac28(const char *p)
{
    CHBString s;
    s.format(fmt080fac28, *(int *)(p + 20));
    return s;
}

extern const char fmt080fae24[] __asm__("s_093e7c64");
CHBString f080fae24(const char *p) __asm__("FUN_080fae24");
CHBString f080fae24(const char *p)
{
    CHBString s;
    s.format(fmt080fae24, *(int *)(p + 8));
    return s;
}
