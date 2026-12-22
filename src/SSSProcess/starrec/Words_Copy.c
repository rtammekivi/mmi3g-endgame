/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "chart.h"

void Words_Copy(const int *src, int *dest, int count)
{
    const int *p = src;
    const int *end = src + (count >> 3);

    while (p < end) {
        *dest++ = *p++;
        *dest++ = *p++;
        *dest++ = *p++;
        *dest++ = *p++;
        *dest++ = *p++;
        *dest++ = *p++;
        *dest++ = *p++;
        *dest++ = *p++;
    }
    end = src + count;
    while (p < end)
        *dest++ = *p++;
}
