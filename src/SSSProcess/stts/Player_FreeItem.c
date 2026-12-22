/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int Player_FreeItem(void *pool, struct PlayItem **item)
{
    int ret = 0;
    int status;

    if (pool == 0 || item == 0) {
        ret = 1;
    } else if (*item == 0) {
        ret = 1;
    } else {
        if ((*item)->map == 0 && (*item)->data != 0) {
            internStarRec_PAL_free((*item)->data);
            (*item)->data = 0;
        }
        if ((*item)->map != 0) {
            if ((*item)->thread != 0) {
                (*item)->state = 5;
                if (StarRec_PAL_ThreadWait((*item)->thread, &status) != 0)
                    ret = 1;
                if (StarRec_PAL_ThreadDeInit(&(*item)->thread) != 0)
                    ret = 1;
            }
            if (StarRec_PAL_UnmapFile(&(*item)->map, &(*item)->data) != 0)
                ret = 1;
            if ((*item)->sema != 0 && StarRec_PAL_SemaDeInit(&(*item)->sema) != 0)
                ret = 1;
        }
        internStarRec_PAL_free(*item);
        *item = 0;
    }
    return ret;
}

