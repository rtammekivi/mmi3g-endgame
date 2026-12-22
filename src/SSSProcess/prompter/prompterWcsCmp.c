/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer -nopad */
#include "prompter.h"

int prompterWcsCmp(const unsigned short *a, const unsigned short *b) __asm__("FUN_08057478");

int prompterWcsCmp(const unsigned short *a, const unsigned short *b)
{
    int ret = 0;

    if (a == 0) {
        ret = 1;
    } else if (b == 0) {
        ret = 1;
    } else {
        while (*a == *b && *a != 0) {
            a++;
            b++;
        }
        if (*a != *b)
            ret = 1;
    }
    return ret;
}
