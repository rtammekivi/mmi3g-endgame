/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

int WideText_CompareLength(const unsigned int *a, const unsigned int *b)
{
    int ret;

    while (*a == *b && *a != 0) {
        a++;
        b++;
    }
    if (*a > *b)
        ret = 1;
    else
        ret = *b != 0 ? -1 : 0;
    while (*a != 0 && *b != 0) {
        a++;
        b++;
    }
    if (*a == 0) {
        if (*b != 0)
            ret = -1;
    } else {
        ret = 1;
    }
    return ret;
}

