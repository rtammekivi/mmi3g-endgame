/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 */
#include "CHBString.h"
extern CHBString g08f9fad8 __asm__("d_09d778b0");
extern const char s08f9fad8[] __asm__("s_099491e8");
CHBString f08f9fad8() __asm__("FUN_08f9fad8");
CHBString f08f9fad8()
{
    if (g08f9fad8.isEmpty())
        return CHBString(s08f9fad8);
    return g08f9fad8;
}

extern CHBString g08fa4b28 __asm__("d_09d77cdc");
extern const char s08fa4b28[] __asm__("s_0994c324");
CHBString f08fa4b28() __asm__("FUN_08fa4b28");
CHBString f08fa4b28()
{
    if (g08fa4b28.isEmpty())
        return CHBString(s08fa4b28);
    return g08fa4b28;
}
