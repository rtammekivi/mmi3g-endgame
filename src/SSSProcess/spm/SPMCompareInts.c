/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

int SPMCompareInts(const unsigned *a, const unsigned *b) __asm__("FUN_0807a78c");

int SPMCompareInts(const unsigned *a, const unsigned *b)
{
    if (a == 0 || b == 0)
        return 0;
    if (*a < *b)
        return -1;
    if (*a == *b)
        return 0;
    return 1;
}
