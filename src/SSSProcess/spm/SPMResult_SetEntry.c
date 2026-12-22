/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "result.h"

int SPMResult_SetEntry(struct SPMResult *result, unsigned index, char *str, int value) __asm__("FUN_08082090");

int SPMResult_SetEntry(struct SPMResult *result, unsigned index, char *str, int value)
{
    int ret = 1;

    if (result == 0 || str == 0 || StarRec_PAL_MutexWait(result->mutex) != 0) {
        ret = 0;
    } else {
        if (result->entries != 0 && index < result->columns) {
            result->entries[index].str = str;
            result->entries[index].f4 = value;
        } else {
            ret = 0;
        }
        if (StarRec_PAL_MutexSignal(result->mutex) != 0)
            ret = 0;
    }
    return ret;
}
