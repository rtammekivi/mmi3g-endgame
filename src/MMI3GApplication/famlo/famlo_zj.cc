/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
extern const char str083246dc[] __asm__("s_09488d54");
CHBString f083246dc(const char *p) __asm__("FUN_083246dc");
CHBString f083246dc(const char *p)
{
    return *(const CHBString *)(p + 8) + CHBString(str083246dc);
}

extern const char str08324728[] __asm__("s_09488d5c");
CHBString f08324728(const char *p) __asm__("FUN_08324728");
CHBString f08324728(const char *p)
{
    return *(const CHBString *)(p + 8) + CHBString(str08324728);
}

extern const char str08324774[] __asm__("s_09488d68");
CHBString f08324774(const char *p) __asm__("FUN_08324774");
CHBString f08324774(const char *p)
{
    return *(const CHBString *)(p + 8) + CHBString(str08324774);
}
