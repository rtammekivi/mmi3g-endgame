/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

void StarRec_PAL_qsort(void *base, unsigned count, unsigned size, int (*compare)(const char **a, const char **b));
int SPMCompareStringPtrs(const char **a, const char **b) __asm__("FUN_0807a7f4");
int SPMSortStrings(const char **strings, unsigned count) __asm__("FUN_0807a7bc");

int SPMSortStrings(const char **strings, unsigned count)
{
    int ret = 1;

    if (strings == 0 || count == 0)
        ret = 0;
    else
        StarRec_PAL_qsort(strings, count, 4, SPMCompareStringPtrs);
    return ret;
}
