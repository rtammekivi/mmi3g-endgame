/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

int SPMCompareStringPtrs(const char **a, const char **b) __asm__("FUN_0807a7f4");

int SPMCompareStringPtrs(const char **a, const char **b)
{
    const char *s;
    const char *t;

    if (a == 0 || b == 0)
        return 0;
    s = *a;
    t = *b;
    if (s == 0 || t == 0)
        return 0;
    return StarRec_PAL_strcmp(s, t);
}
