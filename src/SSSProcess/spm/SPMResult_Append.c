/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "result.h"

int SPMResult_Append(struct SPMResult *result, struct SPMResultItem *item) __asm__("FUN_08081afc");

int SPMResult_Append(struct SPMResult *result, struct SPMResultItem *item)
{
    int ret;

    if (result == 0 || item == 0) {
        ret = 0;
    } else if (StarRec_PAL_MutexWait(result->mutex) != 0) {
        ret = 0;
    } else {
        ret = 1;
        if ((unsigned)result->count >= (unsigned)result->max)
            ret = 0;
        if (ret == 1) {
            if (result->last == 0) {
                result->last = item;
                result->first = item;
                result->count++;
            } else {
                result->last->next = item;
                result->last = item;
                result->count++;
            }
        }
        if (StarRec_PAL_MutexSignal(result->mutex) != 0)
            ret = 0;
    }
    return ret;
}
