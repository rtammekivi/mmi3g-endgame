/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 */
#include "CHBString.h"
const CHBString &at08f6f3c4(int *, int) __asm__("FUN_0806c590");
extern const char s08f6f3c4[] __asm__("d_09931430");
CHBString f08f6f3c4(int *l, int i) __asm__("FUN_08f6f3c4");
CHBString f08f6f3c4(int *l, int i)
{
    if (i >= *l)
        return CHBString(s08f6f3c4);
    return at08f6f3c4(l, i);
}

const CHBString &at08f6f6ac(int *, int) __asm__("FUN_0806c590");
extern const char s08f6f6ac[] __asm__("d_0993144c");
CHBString f08f6f6ac(int *l, int i) __asm__("FUN_08f6f6ac");
CHBString f08f6f6ac(int *l, int i)
{
    if (i >= *l)
        return CHBString(s08f6f6ac);
    return at08f6f6ac(l, i);
}
