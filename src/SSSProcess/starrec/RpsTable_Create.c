/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "signal.h"

int RpsTable_Create(struct RpsTable **handle, struct RpsInfo *info)
{
    struct RpsTable *table;
    int count;
    int ret = 0xa410;

    if (info != 0 && handle != 0) {
        table = internStarRec_PAL_calloc(1, sizeof(*table));
        count = info->count;
        if (table != 0) {
            table->values = internStarRec_PAL_calloc(count + 1, sizeof(int));
            if (table->values != 0)
                ret = 0;
        }
        if (ret != 0)
            RpsTable_Free(&table);
        *handle = table;
    }
    return ret;
}
