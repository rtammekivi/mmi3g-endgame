/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

extern char s_08156b8c[], s_08156b90[], s_08156b98[], s_08156b9c[];

int SaopDbgInfo_Trace(struct SaopDbgInfo *dbg, int module, const char *name, unsigned int channel, int size, const void *data)
{
    int ret = 0;
    dynstring_t *str = 0;
    const char *key = 0;
    int no = 0;

    if (dbg != 0 && dbg->f16[module] != 0) {
        if (dbg->channels < channel)
            ret = 1;
        else if (dynstring_init(&str) != 0)
            ret = 7;
        else {
            if (channel != 0) {
                if (dbg->channelOn[module][channel - 1] != 1)
                    goto done;
                no = channel;
                key = s_08156b8c;
            }
            if (dynstring_append(str, s_08156b90, dbg->instId, name) != 0)
                ret = 7;
            else {
                if (size == 0 || data == 0 || dbg->dataOn[module] != 1) {
                    size = 0;
                    data = 0;
                }
                if (dbg->trace(s_08156b9c, size, key, no, s_08156b98, str->str, data) != 0)
                    ret = 7;
            }
            if (dynstring_deInit(&str) != 0)
                ret = 7;
        }
    }
done:
    return ret;
}
