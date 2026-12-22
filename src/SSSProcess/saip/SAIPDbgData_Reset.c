/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SAIPDbgData_Reset(struct SAIPDbgData *dbg, void *sse)
{
    int ret = 1;

    if (dbg == 0)
        ret = 5;
    else {
        if (dbg->callbacks != 0) {
            if (sse != 0)
                SAIPDbgData_DeRegisterCallbacks(dbg, sse);
        }
        SAIPDbgData_ResetChannels(dbg);
        if (dbg->modes != 0)
            StarRec_PAL_memset(dbg->modes, 0, 32);
    }
    return ret;
}
