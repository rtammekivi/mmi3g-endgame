/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

struct QueueStatus {
    int count;
    int f4[2];
};

int ExportChannel_DeInit(struct ChanRef **ref)
{
    int ret = 0;
    void *handle = 0;
    struct QueueStatus status;
    int i;
    struct Chan *chan;

    if (ref == 0) {
        ret = 1;
    } else if (*ref == 0) {
        ret = 1;
    } else if ((*ref)->chan == 0 || (chan = (*ref)->chan)->state == 2) {
        ret = 4;
    } else {
        if (MsgQueue_GetStatus(chan->queue, (int *)&status) == 0) {
            for (i = 0; i < status.count; i++) {
                if (MsgQueue_ReceiveMsg(chan->queue, &handle) == 0 && handle != 0 && handle != chan->info
                    && handle != chan->control)
                    ExportChannel_Close(chan, &handle);
            }
        }
        if (chan->queue != 0 && MsgQueue_DeInit(&chan->queue) != 0)
            ret = 4;
        if (ExportConfig_Free(chan, chan->config) != 0)
            ret = 4;
        internStarRec_PAL_free((*ref)->chan);
        (*ref)->chan = 0;
        internStarRec_PAL_free(*ref);
        *ref = 0;
    }
    return ret;
}
