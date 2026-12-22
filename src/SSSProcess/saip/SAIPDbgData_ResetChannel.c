/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SAIPDbgData_ResetChannel(struct SAIPDbgData *dbg, unsigned int no)
{
    int ret = 1;

    if (dbg == 0)
        ret = 5;
    else if (dbg->channelModes == 0)
        ret = 4;
    else if (no > 4)
        ret = 4;
    else if (dbg->channelModes[no] == 0)
        ret = 3;
    else
        StarRec_PAL_memset(dbg->channelModes[no], 0, 256);
    return ret;
}
