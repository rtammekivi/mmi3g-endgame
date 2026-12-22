/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815b04c[], s_0815b090[], s_0815b098[], s_0815b0a8[];

int SAIPDbgData_Dump(struct SAIPDbgData *dbg, unsigned int module, unsigned int size, const void *data,
                     const char *name, unsigned int channel)
{
    int ret = 1;
    dynstring_t *str = 0;
    const char *key = 0;
    int mode;
    unsigned int no;

    if (dbg == 0)
        ret = 5;
    else if (dbg->trace != 0) {
        if (module > 8 || channel > 64)
            ret = 4;
        else if (dynstring_init(&str) != 0 || dynstring_append(str, s_0815b098, dbg->instId, name) != 0)
            ret = 3;
        else {
            mode = dbg->modes[module];
            if (mode != 0 && module <= 3) {
                if (channel != 0) {
                    if (dbg->channelModes[module] == 0)
                        ret = 4;
                    else {
                        key = s_0815b0a8;
                        no = channel - 1;
                        mode = dbg->channelModes[module][no];
                    }
                }
            }
            switch (mode) {
            case 2:
                dbg->trace(s_0815b090, 0, key, channel, s_0815b04c, str->str, 0);
                break;
            case 1:
                dbg->trace(s_0815b090, size, key, channel, s_0815b04c, str->str, data);
                break;
            }
            if (str != 0)
                dynstring_deInit(&str);
        }
    }
    return ret;
}
