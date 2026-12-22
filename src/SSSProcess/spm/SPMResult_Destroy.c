/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "result.h"

int SPMResult_Destroy(struct SPMResult **result) __asm__("FUN_08081a90");

int SPMResult_Destroy(struct SPMResult **result)
{
    int ret = 1;

    if (result == 0 || *result == 0) {
        ret = 0;
    } else if (SPMResult_Reset(*result) != 1) {
        ret = 0;
    } else if (StarRec_PAL_MutexDeInit(&(*result)->mutex) != 0) {
        ret = 0;
    } else {
        if ((*result)->buffer != 0) {
            internStarRec_PAL_free((*result)->buffer);
            (*result)->buffer = 0;
        }
        (*result)->bufferSize = 0;
        internStarRec_PAL_free(*result);
        *result = 0;
    }
    return ret;
}
