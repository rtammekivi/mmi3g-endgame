/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "lists.h"

int WideText_Compare(const unsigned int *a, const unsigned int *b)
{
    while (*a != 0 && *a == *b) {
        a++;
        b++;
    }
    if (*a < *b)
        return -1;
    return *a != 0;
}

