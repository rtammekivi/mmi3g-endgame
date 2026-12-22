/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "result.h"

int SPMResult_Reset(struct SPMResult *result)
{
    struct SPMResultItem *next;
    int i;
    int ret = 1;

    if (result == 0 || StarRec_PAL_MutexWait(result->mutex) != 0) {
        ret = 0;
    } else {
        while (result->count > 0 && result->first != 0) {
            next = result->first->next;
            for (i = 0; i < result->columns; i++) {
                if (result->first->strings[i] != 0) {
                    internStarRec_PAL_free(result->first->strings[i]);
                    result->first->strings[i] = 0;
                }
            }
            internStarRec_PAL_free(result->first->strings);
            result->first->strings = 0;
            internStarRec_PAL_free(result->first);
            result->first = next;
            result->count--;
        }
        result->count = 0;
        result->last = 0;
        result->current = 0;
        result->previous = 0;
        if (result->entries != 0) {
            for (i = 0; i < result->columns; i++) {
                internStarRec_PAL_free(result->entries[i].str);
                result->entries[i].str = 0;
            }
            internStarRec_PAL_free(result->entries);
            result->entries = 0;
        }
        result->columns = 0;
        result->f28 = 0;
        if (result->f56 != 0) {
            internStarRec_PAL_free(result->f56);
            result->f56 = 0;
        }
        if (result->f60 != 0) {
            internStarRec_PAL_free(result->f60);
            result->f60 = 0;
        }
        if (result->f64 != 0) {
            internStarRec_PAL_free(result->f64);
            result->f64 = 0;
        }
        result->separator = ';';
        result->f40 = 0;
        if (StarRec_PAL_MutexSignal(result->mutex) != 0)
            ret = 0;
    }
    return ret;
}
