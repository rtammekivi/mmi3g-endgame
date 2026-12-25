/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int SttsJob_Send(struct SttsJob *self, void *msg)
{
    int ret = 0;
    struct SttsJob *job = self;
    int err;

    if (job == 0 || msg == 0) {
        ret = 1;
    } else if (job->kind != 1) {
        ret = 10;
    } else {
        if (StarRec_PAL_MutexWait(job->mutex) != 0)
            ret = 10;
        if (job->state == 4)
            ret = StarRec_PAL_MutexSignal(job->mutex) != 0 ? 10 : 9;
        if (ret == 0) {
            if (job->state < 1 || job->state > 2 || job->owner == 0) {
                StarRec_PAL_MutexSignal(job->mutex);
                ret = 2;
            } else {
                err = MsgQueue_TrySendMsg(job->queue, msg, 0);
                switch (err) {
                case 0:
                    if (job->state != 2)
                        job->state = 2;
                    break;
                case 4:
                    ret = 10;
                    break;
                default:
                    ret = 10;
                    break;
                }
                if (StarRec_PAL_MutexSignal(job->mutex) != 0)
                    ret = 10;
            }
        }
    }
    return ret;
}

