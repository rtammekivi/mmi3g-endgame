/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

void Rps_Free(struct Rps **handle)
{
    struct Rps *rps = *handle;
    struct RpsItem *item;

    if (rps != 0) {
        if (rps->items != 0) {
            while (--rps->count != -1) {
                item = &rps->items[rps->count];
                STARREC_FREE(item->name);
                if ((unsigned char)item->type == 7)
                    STARREC_FREE(*item->value);
            }
            STARREC_FREE(rps->items);
        }
        STARREC_FREE(rps->buf);
    }
    STARREC_FREE(*handle);
}
