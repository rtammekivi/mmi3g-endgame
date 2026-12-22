/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815b04c[], s_0815b090[], s_0815b098[], s_0815b0a0[], s_0815b0a8[];

int SAIPDbgData_DumpSrcChannels(struct SAIPDbgData *dbg, short **data, unsigned int cnt, int frames)
{
    int ret = 1;
    unsigned int i = 0;
    int err = 0;
    unsigned int size = 0;
    short *buf = 0;

    if (dbg == 0 || data == 0 || cnt == 0 || frames == 0) {
        ret = 4;
    } else if (dbg->channelModes[2] == 0) {
        ret = 3;
    } else if (dynstring_reset(dbg->name) != 0) {
        ret = 3;
    } else if (dynstring_append(dbg->name, s_0815b098, dbg->instId, s_0815b0a0) != 0) {
        ret = 3;
    } else {
        for (i = 0; i < cnt; i++) {
            switch (dbg->channelModes[2][i]) {
            case 1:
                buf = data[i];
                size = frames * 2;
                dbg->trace(s_0815b090, size, s_0815b0a8, i + 1, s_0815b04c, dbg->name->str, buf);
                break;
            case 2:
                dbg->trace(s_0815b090, size, s_0815b0a8, i + 1, s_0815b04c, dbg->name->str, buf);
                break;
            }
        }
    }
    return ret;
}
