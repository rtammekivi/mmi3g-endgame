/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SAIPDbgData_SetMode(struct SAIPDbgData *dbg, unsigned int mode, unsigned int *channels, unsigned int cnt, int data)
{
    int ret = 1;
    unsigned int i;
    unsigned int no;

    if (dbg == 0)
        ret = 5;
    else if (cnt > 64)
        ret = 4;
    else if (mode == 8) {
        ret = SAIPDbgData_ResetChannels(dbg);
        if (dbg->modes != 0)
            StarRec_PAL_memset(dbg->modes, 0, 32);
    } else {
        if (data != 0)
            dbg->modes[mode] = 1;
        else
            dbg->modes[mode] = 2;
        if (mode <= 3) {
            if (dbg->channelModes[mode] == 0)
                ret = 3;
            else if (channels == 0 || cnt == 0)
                ret = 4;
            else {
                ret = SAIPDbgData_ResetChannel(dbg, mode);
                if (ret == 1) {
                    for (i = 0; i < cnt; i++) {
                        if (channels[i] != 0) {
                            no = channels[i] - 1;
                            if (data != 0)
                                dbg->channelModes[mode][no] = 1;
                            else
                                dbg->channelModes[mode][no] = 2;
                        }
                    }
                }
            }
        }
    }
    return ret;
}
