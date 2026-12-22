/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

extern char PNet_utf8[] __asm__("d_08180be8");

int PNet_ToUtf8(const unsigned short *text, int begin, int end)
{
    int ret = 0;
    char *out = PNet_utf8;
    int left = 1000;
    int i;

    for (i = begin; i < end; i++)
        ret = UTF8_Code(text[i], &out, &left);
    *out = 0;
    return ret;
}
