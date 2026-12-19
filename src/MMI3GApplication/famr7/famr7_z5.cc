/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKc=0x08078040 */
#include "CHBString.h"
const CHBString &at08f6f374(int *, int) __asm__("FUN_0806c590");
extern const char s08f6f374[] __asm__("d_09931430");
CHBString f08f6f374(char *self, int i) __asm__("FUN_08f6f374");
CHBString f08f6f374(char *self, int i)
{
    int *l = (int *)(self + 16);
    if (i >= *l)
        return CHBString(s08f6f374);
    return at08f6f374(l, i);
}

const CHBString &at08f6f65c(int *, int) __asm__("FUN_0806c590");
extern const char s08f6f65c[] __asm__("d_0993144c");
CHBString f08f6f65c(char *self, int i) __asm__("FUN_08f6f65c");
CHBString f08f6f65c(char *self, int i)
{
    int *l = (int *)(self + 16);
    if (i >= *l)
        return CHBString(s08f6f65c);
    return at08f6f65c(l, i);
}
