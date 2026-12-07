/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZGVZ9f087b7964PcE1s=0x09cfa1ec _ZZ9f087b7964PcE1s=0x09cfa1f4 __tcf_0=0x087b7948 atexit=0x0804bfac */
#pragma interface
#include "CHBString.h"
extern const char s0960fe34[] __asm__("s_0960fe34");

char *f087b7964(char *self) __asm__("FUN_087b7964");
char *f087b7964(char *self)
{
    static CHBString s;
    const char *c = ((CHBString *)(self + 0x3b4))->c_str();
    int *a = (int *)(self + 0x37c);
    s.format(s0960fe34, a[12], a[13], c);
    return (char *)s.c_str();
}
