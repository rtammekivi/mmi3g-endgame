/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "result.h"

int SPMResult_Create(struct SPMResult **result, int max) __asm__("FUN_080818e8");

int SPMResult_Create(struct SPMResult **result, int max)
{
    int ret = 1;

    if (max > 0 && result != 0) {
        *result = internStarRec_PAL_malloc(72);
        if (*result == 0) {
            ret = 0;
        } else if (StarRec_PAL_MutexInit(&(*result)->mutex) != 0) {
            ret = 0;
        } else {
            (*result)->first = 0;
            (*result)->last = 0;
            (*result)->current = 0;
            (*result)->previous = 0;
            (*result)->count = 0;
            (*result)->max = max;
            (*result)->f28 = 0;
            (*result)->columns = 0;
            (*result)->entries = 0;
            (*result)->f56 = 0;
            (*result)->f60 = 0;
            (*result)->f64 = 0;
            (*result)->f40 = 0;
            (*result)->f44 = 0;
            (*result)->bufferSize = 0;
            (*result)->buffer = 0;
        }
    } else {
        if (result != 0)
            *result = 0;
        ret = 0;
    }
    return ret;
}
