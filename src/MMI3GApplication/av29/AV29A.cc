/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 sscanf=0x0804b4d8 */
#include "CHBString.h"

int sscanf(const char *s, const char *fmt, ...) __asm__("FUN_0804b4d8");

extern const char fmt0860b258[] __asm__("s_095a5aa0");

CHBString f0860b258(void *self, const CHBString &s) __asm__("FUN_0860b258");
CHBString f0860b258(void *self, const CHBString &s)
{
    char a[32];
    char b[32];
    char c[32];
    char d[32];
    int e;
    int n = 0;
    sscanf(s.c_str(), fmt0860b258, a, &e, b, &n, c, d);
    return CHBString(a);
}
