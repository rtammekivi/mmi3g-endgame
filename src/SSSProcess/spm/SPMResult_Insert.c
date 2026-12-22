/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "result.h"

int SPMResult_Insert(struct SPMResult *result, struct SPMResultItem *item) __asm__("FUN_08081b78");

int SPMResult_Insert(struct SPMResult *result, struct SPMResultItem *item)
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
            if (result->current != 0) {
                item->next = result->current;
                if (result->current == result->first)
                    result->first = item;
                else
                    result->previous->next = item;
                result->current = item;
                result->previous = item;
                result->count++;
                result->current = item->next;
            } else if (result->last != 0) {
                result->last->next = item;
                result->last = item;
                item->next = 0;
                result->count++;
                result->previous = result->last;
                result->current = item;
            } else {
                result->last = item;
                result->first = item;
                item->next = 0;
                result->count++;
                result->previous = 0;
                result->current = item;
            }
        }
        if (StarRec_PAL_MutexSignal(result->mutex) != 0)
            ret = 0;
    }
    return ret;
}
