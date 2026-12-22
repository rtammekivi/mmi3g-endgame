/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "result.h"

int SPMResult_Next(struct SPMResult *result, struct SPMResultItem **item) __asm__("FUN_08082220");

int SPMResult_Next(struct SPMResult *result, struct SPMResultItem **item)
{
    int ret = 1;

    if (result == 0 || item == 0 || StarRec_PAL_MutexWait(result->mutex) != 0) {
        ret = 0;
    } else {
        if (result->current != 0) {
            *item = result->current;
            result->previous = result->current;
            result->current = result->current->next;
        } else {
            ret = 0;
        }
        if (StarRec_PAL_MutexSignal(result->mutex) != 0)
            ret = 0;
    }
    return ret;
}
