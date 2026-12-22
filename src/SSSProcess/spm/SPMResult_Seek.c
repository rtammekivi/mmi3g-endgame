/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "result.h"

int SPMResult_FreeItem(struct SPMResultItem **item, int columns) __asm__("FUN_08081c2c");
int SPMResult_Seek(struct SPMResult *result, unsigned index, int *found) __asm__("FUN_08081cb8");

int SPMResult_Seek(struct SPMResult *result, unsigned index, int *found)
{
    struct SPMResultItem *item = 0;
    int ret = 1;

    if (result == 0) {
        ret = 0;
    } else if (found == 0) {
        ret = 0;
    } else if (result->f28 != 1) {
        ret = 0;
    } else {
        *found = 0;
        if (StarRec_PAL_MutexWait(result->mutex) != 0) {
            ret = 0;
        } else {
            if (result->current == 0) {
                result->current = result->first;
            } else if (index > result->current->index) {
                item = result->current;
                result->previous = item;
                result->current = item->next;
            }
            while (result->current != 0 && index > result->current->index && ret == 1) {
                if (item != 0) {
                    item->next = result->current->next;
                    if (result->current == result->last)
                        result->last = item;
                    ret = SPMResult_FreeItem(&result->current, result->columns);
                    result->current = item->next;
                } else {
                    item = result->current;
                    result->current = item->next;
                    if (item == result->first)
                        result->first = item->next;
                    if (result->last == item)
                        result->last = result->first;
                    ret = SPMResult_FreeItem(&item, result->columns);
                    item = 0;
                    result->previous = 0;
                }
                result->count--;
            }
            if (result->current != 0 && index == result->current->index)
                *found = 1;
            if (StarRec_PAL_MutexSignal(result->mutex) != 0)
                ret = 0;
        }
    }
    return ret;
}
