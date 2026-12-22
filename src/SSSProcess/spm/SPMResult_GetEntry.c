/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "result.h"

int SPMResult_GetEntry(struct SPMResult *result, unsigned index, char **str, int *value) __asm__("FUN_0808210c");

int SPMResult_GetEntry(struct SPMResult *result, unsigned index, char **str, int *value)
{
    int ret = 1;

    if (result == 0 || str == 0 || value == 0 || StarRec_PAL_MutexWait(result->mutex) != 0) {
        ret = 0;
    } else {
        if (result->entries != 0 && index < result->columns) {
            *str = result->entries[index].str;
            *value = result->entries[index].f4;
        } else {
            ret = 0;
        }
        if (StarRec_PAL_MutexSignal(result->mutex) != 0)
            ret = 0;
    }
    return ret;
}
