/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "scl.h"

int SCL_Free(struct SCL **scl) __asm__("FUN_08083e00");

int SCL_Free(struct SCL **scl)
{
    int ret = 1;

    if (scl == 0 || *scl == 0) {
        ret = 0;
    } else {
        ret = StarRec_PAL_MutexDeInit(&(*scl)->mutex) == 0;
        if ((*scl)->name != 0) {
            internStarRec_PAL_free((*scl)->name);
            (*scl)->name = 0;
        }
        if ((*scl)->title != 0) {
            internStarRec_PAL_free((*scl)->title);
            (*scl)->title = 0;
        }
        if ((*scl)->collation != 0) {
            internStarRec_PAL_free((*scl)->collation);
            (*scl)->collation = 0;
        }
        if ((*scl)->language != 0) {
            internStarRec_PAL_free((*scl)->language);
            (*scl)->language = 0;
        }
        if ((*scl)->f56 != 0) {
            internStarRec_PAL_free((*scl)->f56);
            (*scl)->f56 = 0;
        }
        if ((*scl)->f52 != 0) {
            internStarRec_PAL_free((*scl)->f52);
            (*scl)->f52 = 0;
        }
        if ((*scl)->data != 0) {
            if ((*scl)->data->data != 0) {
                internStarRec_PAL_free((*scl)->data->data);
                (*scl)->data->data = 0;
            }
            internStarRec_PAL_free((*scl)->data);
            (*scl)->data = 0;
        }
        if ((*scl)->pattern != 0) {
            if ((*scl)->pattern->data != 0) {
                internStarRec_PAL_free((*scl)->pattern->data);
                (*scl)->pattern->data = 0;
            }
            internStarRec_PAL_free((*scl)->pattern);
            (*scl)->pattern = 0;
        }
        internStarRec_PAL_free(*scl);
        *scl = 0;
    }
    return ret;
}
