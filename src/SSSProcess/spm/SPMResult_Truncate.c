/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "result.h"

int SPMResult_FreeItem(struct SPMResultItem **item, int columns) __asm__("FUN_08081c2c");
int SPMResult_Truncate(struct SPMResult *result) __asm__("FUN_08081dc4");

int SPMResult_Truncate(struct SPMResult *result)
{
    struct SPMResultItem *start;
    int ret = 1;
    struct SPMResultItem *item;

    if (result == 0) {
        ret = 0;
    } else if (result->f28 != 1) {
        ret = 0;
    } else if (result->current != 0) {
        item = result->current;
        start = result->current;
        result->current = item->next;
        for (; result->current != 0 && ret == 1;) {
            item->next = result->current->next;
            ret = SPMResult_FreeItem(&result->current, result->columns);
            result->count--;
            result->current = item->next;
        }
        if (ret == 1 && start != result->current) {
            result->last = start;
            result->previous = 0;
        }
    } else {
        ret = 0;
    }
    return ret;
}
