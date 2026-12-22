/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int SttsJob_Abort(struct SttsJob *handle)
{
    int ret = 0;
    struct SttsJob *job = handle;

    if (job == 0) {
        ret = 1;
    } else if (StarRec_PAL_MutexWait(job->mutex) != 0) {
        ret = 10;
    } else {
        if (job->active == 1) {
            if (job->state != 0)
                ret = 2;
            else if (STTS_Abort(d_0817f9f0, job->owner) != 0)
                ret = 10;
            job->active = 0;
        } else if (job->state == 0 || job->state == 4) {
            ret = 2;
        } else {
            job->state = 4;
            if (job->kind == 1) {
                if (MsgQueue_SendMsg(job->queue, 0, 0) != 0)
                    ret = 10;
                else if (StarRec_PAL_SemaSignal(job->sema) != 0)
                    ret = 10;
            } else {
                ret = SttsJob_Finish(job);
            }
        }
        if (StarRec_PAL_MutexSignal(job->mutex) != 0)
            ret = 10;
    }
    return ret;
}
