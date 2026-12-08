/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

extern const char fmt08492c00[] __asm__("s_0952465c");
extern const char fmt0849e05c[] __asm__("s_0952b85c");

CHBString format08492c00(int n) __asm__("FUN_08492c00");
CHBString format08492c00(int n)
{
    CHBString s;
    s.format(fmt08492c00, n);
    return s;
}

CHBString format0849e05c(int n) __asm__("FUN_0849e05c");
CHBString format0849e05c(int n)
{
    CHBString s;
    s.format(fmt0849e05c, n);
    return s;
}
