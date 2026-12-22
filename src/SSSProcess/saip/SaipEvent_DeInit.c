/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SaipEvent_DeInit(struct SaipEvent **event)
{
    int ret = 1;
    unsigned int i = 0;
    char **params;

    if (event == 0)
        ret = 5;
    else if (*event != 0) {
        if ((*event)->destAddr != 0) {
            internStarRec_PAL_free((*event)->destAddr);
            (*event)->destAddr = 0;
        }
        params = (*event)->params;
        for (; (*event)->paramCnt != 0 && i < 10; i++) {
            if (params[i] != 0) {
                internStarRec_PAL_free(params[i]);
                params[i] = 0;
                (*event)->paramCnt--;
            }
        }
        internStarRec_PAL_free(*event);
        *event = 0;
    }
    return ret;
}
