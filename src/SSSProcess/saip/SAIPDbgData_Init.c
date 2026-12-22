/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

static inline int SAIPDbgData_InitChannels(struct SAIPDbgData *dbg)
{
    int ret = 1;
    unsigned int i = 0;
    unsigned int cnt = 5;

    if (dbg->channelModes != 0)
        ret = SAIPDbgData_ResetChannels(dbg);
    else {
        dbg->channelModes = internStarRec_PAL_calloc(5, sizeof(*dbg->channelModes));
        if (dbg->channelModes == 0)
            ret = 2;
        else {
            for (; i < cnt && ret == 1;) {
                dbg->channelModes[i] = internStarRec_PAL_calloc(64, sizeof(**dbg->channelModes));
                if (dbg->channelModes[i] == 0)
                    ret = 2;
                else
                    i++;
            }
        }
    }
    return ret;
}

int SAIPDbgData_Init(struct SAIPDbgData **out, void *trace, void *cdispatcher, int instId)
{
    int ret = 1;
    int err = 0;
    int res = 0;
    struct SAIPDbgData *dbg;

    if (out == 0) {
        ret = 4;
    } else if (cdispatcher == 0) {
        ret = 4;
    } else if (instId == 0) {
        ret = 4;
    } else {
        dbg = internStarRec_PAL_calloc(1, sizeof(*dbg));
        if (dbg == 0) {
            ret = 2;
        } else {
            dbg->cdispatcher = cdispatcher;
            dbg->parser = 0;
            dbg->requests = 0;
            dbg->callbacks = 0;
            dbg->instId = instId;
            if (GCFParse_Init(&dbg->parser) != 0) {
                ret = 3;
            } else if (dynstring_init(&dbg->name) != 0) {
                ret = 3;
            } else if ((err = SAIPDbgData_InitChannels(dbg)) != 1) {
                ret = 3;
            } else {
                dbg->modes = internStarRec_PAL_calloc(8, sizeof(*dbg->modes));
                if (dbg->modes == 0) {
                    ret = 2;
                } else {
                    dbg->trace = trace;
                    *out = dbg;
                }
            }
        }
        if (ret != 1) {
            if (dbg != 0)
                internStarRec_PAL_free(dbg);
            *out = 0;
        }
    }
    return ret;
}
