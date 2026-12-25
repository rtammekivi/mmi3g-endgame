/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815b044[], s_0815b04c[], s_0815b050[];

int SAIPDbgData_SSECallback(int id, unsigned int size, const void *data, struct SAIPDbgData *self)
{
    int ret = 0;
    int found = 0;
    int type = 0;
    const void *outData = 0;
    int res = 0;
    int err = 0;
    unsigned int outSize = 0;
    dynstring_t *str = 0;
    struct SaipSseCb *cb;
    int find;
    int done;
    int *pf;
    int *pt;
    struct SAIPDbgData *dbg = self;

    if (dbg == 0)
        ret = 4352;
    else {
        err = dbg == 0;
        pf = &found;
        pt = &type;
        cb = dbg->callbacks;
        find = 1;
        done = 0;
        *pf = err;
        *pt = err;
        while (cb != 0 && find == 1 && !done) {
            if (cb->id == id) {
                done = 1;
                *pf = done;
                *pt = cb->type;
            } else
                cb = cb->next;
        }
        if (find != 1)
            ret = 4352;
        else if (dynstring_init(&str) != 0)
            ret = 4352;
        else if (dynstring_append(str, s_0815b044, dbg->instId, id) != 0)
            ret = 4352;
        else if (found == 1) {
            if (type == 1) {
                outSize = size;
                outData = data;
            }
            if (dbg->trace(s_0815b050, outSize, 0, id, s_0815b04c, str->str, outData) != 0)
                ret = 4352;
        }
    }
    if (str != 0 && dbg != 0)
        dynstring_deInit(&str);
    return ret;
}
