/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

static inline int SAIPDbgData_FreeCallbacks(struct SAIPDbgData *dbg)
{
    int ret = 1;
    struct SaipSseCb *cb;
    int err = 0;
    struct SaipSseCb *next;

    if (dbg == 0)
        ret = 5;
    else {
        next = dbg->callbacks;
        while (next != 0) {
            cb = next;
            next = cb->next;
            internStarRec_PAL_free(cb);
        }
        dbg->callbacks = 0;
    }
    return ret;
}

static inline int SAIPDbgData_FreeChannels(struct SAIPDbgData *dbg)
{
    int ret = 1;
    unsigned int cnt = 5;
    unsigned int i = 0;
    int err = 0;

    if (dbg == 0)
        ret = 5;
    else {
        for (; i < cnt; i++) {
            if (dbg->channelModes[i] != 0) {
                internStarRec_PAL_free(dbg->channelModes[i]);
                dbg->channelModes[i] = 0;
            }
        }
        internStarRec_PAL_free(dbg->channelModes);
        dbg->channelModes = 0;
    }
    return ret;
}

int SAIPDbgData_DeInit(struct SAIPDbgData **dbg, void *sse)
{
    int err;
    int ret = 1;

    if (dbg == 0)
        ret = 5;
    else if (*dbg != 0) {
        if ((*dbg)->requests != 0) {
            if (SAIPDbgData_FreeRequests(*dbg) != 1)
                ret = 3;
        }
        if ((*dbg)->modes != 0) {
            internStarRec_PAL_free((*dbg)->modes);
            (*dbg)->modes = 0;
        }
        if ((*dbg)->name != 0)
            dynstring_deInit(&(*dbg)->name);
        if ((*dbg)->callbacks != 0) {
            if (sse == 0) {
                ret = 3;
                err = SAIPDbgData_FreeCallbacks(*dbg);
            } else
                err = SAIPDbgData_DeRegisterCallbacks(*dbg, sse);
            if (err != 1)
                ret = 3;
        }
        if ((*dbg)->parser != 0) {
            if (GCFParse_DeInit(&(*dbg)->parser) != 0)
                ret = 3;
        }
        if ((*dbg)->channelModes != 0)
            ret = SAIPDbgData_FreeChannels(*dbg);
        internStarRec_PAL_free(*dbg);
        *dbg = 0;
    }
    return ret;
}
