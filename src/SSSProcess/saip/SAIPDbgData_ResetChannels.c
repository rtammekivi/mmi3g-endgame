/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SAIPDbgData_ResetChannels(struct SAIPDbgData *dbg)
{
    int ret = 1;
    unsigned int i = 0;
    unsigned int cnt = 5;
    int err;

    if (dbg != 0 && dbg->channelModes != 0) {
        for (; i < cnt; i++) {
            err = SAIPDbgData_ResetChannel(dbg, i);
            if (err != 1)
                ret = err;
        }
    }
    return ret;
}
