/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int SttsJob_Stop(struct SttsJob *job)
{
    int ret = 0;

    if (job == 0) {
        ret = 1;
    } else if (job->kind != 1 || StarRec_PAL_MutexWait(job->mutex) != 0) {
        ret = 10;
    } else {
        if (job->state != 2) {
            ret = 2;
        } else {
            job->state = 3;
            if (MsgQueue_SendMsg(job->queue, 0, 0) != 0)
                ret = 10;
        }
        if (StarRec_PAL_MutexSignal(job->mutex) != 0)
            ret = 10;
    }
    return ret;
}

