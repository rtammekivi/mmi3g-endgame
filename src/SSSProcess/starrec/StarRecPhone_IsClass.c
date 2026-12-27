/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer -fno-regmove */
#include "starrec.h"

extern const unsigned char *const phoneClasses[32] __asm__("d_0817fd94");

int StarRecPhone_IsClass(short code, short cls)
{
    const unsigned char *p;

    if (code < 32 || code > 255)
        return -1;
    if (cls < 0 || cls > 31)
        return -2;
    if (cls == 11)
        return code != 40 && code != 41;
    p = phoneClasses[cls];
    for (;;) {
        char c = *p;

        if (c == 0)
            break;
        p++;
        if (code == (unsigned char)c)
            return 1;
    }
    return 0;
}
