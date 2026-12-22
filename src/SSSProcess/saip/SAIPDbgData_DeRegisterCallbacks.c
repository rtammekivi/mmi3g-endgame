/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SAIPDbgData_DeRegisterCallbacks(struct SAIPDbgData *dbg, void *sse)
{
    int ret = 1;
    struct SaipSseCb *next;
    struct SaipSseCb *cb;

    if (dbg == 0)
        ret = 5;
    else if (sse == 0)
        ret = 4;
    else {
        next = dbg->callbacks;
        while (next != 0) {
            cb = next;
            next = cb->next;
            if (sseDeRegisterCallback(sse, cb->id) != 0)
                ret = 8;
            internStarRec_PAL_free(cb);
        }
        dbg->callbacks = 0;
    }
    return ret;
}
