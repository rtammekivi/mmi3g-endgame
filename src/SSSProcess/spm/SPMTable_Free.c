/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

int SPMTable_Free(void ***table, int count) __asm__("FUN_08081c2c");

int SPMTable_Free(void ***table, int count)
{
    int i = 0;
    int ret = 1;

    if (table == 0 || *table == 0 || count <= 0) {
        ret = 0;
    } else {
        if ((*table)[0] != 0) {
            for (i = 0; i < count; i++) {
                if (((void **)(*table)[0])[i] != 0) {
                    internStarRec_PAL_free(((void **)(*table)[0])[i]);
                    ((void **)(*table)[0])[i] = 0;
                }
            }
            internStarRec_PAL_free((*table)[0]);
            (*table)[0] = 0;
        }
        internStarRec_PAL_free(*table);
        *table = 0;
    }
    return ret;
}
