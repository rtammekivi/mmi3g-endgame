/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "result.h"

int SPMResult_FindEntry(struct SPMResult *result, const char *name, int *index, int *value) __asm__("FUN_08081fc4");

int SPMResult_FindEntry(struct SPMResult *result, const char *name, int *index, int *value)
{
    int ret = 1;
    int i = 0;
    int found = 0;

    if (result == 0 || index == 0 || name == 0 || value == 0) {
        ret = 0;
    } else {
        *index = result->columns;
        if (StarRec_PAL_MutexWait(result->mutex) != 0) {
            ret = 0;
        } else {
            if (result->entries != 0) {
                while (i < result->columns && found == 0) {
                    if (StarRec_PAL_strcmp(name, result->entries[i].str) == 0) {
                        found = 1;
                        *index = i;
                        *value = result->entries[i].f4;
                    }
                    i++;
                }
            } else {
                ret = 0;
            }
            if (StarRec_PAL_MutexSignal(result->mutex) != 0)
                ret = 0;
        }
    }
    if (found == 0)
        ret = 0;
    return ret;
}
