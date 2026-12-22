/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int SttsJob_SetOutput(struct SttsJob *handle, void *output)
{
    int ret = 0;
    struct SttsJob *job = handle;

    if (job == 0 || output == 0) {
        ret = 1;
    } else if (job->kind != 1) {
        ret = 10;
    } else {
        if (StarRec_PAL_MutexWait(job->mutex) != 0)
            ret = 10;
        if (job->state == 4)
            ret = StarRec_PAL_MutexSignal(job->mutex) != 0 ? 10 : 9;
        if (ret == 0) {
            if (job->state < 2 || job->state > 3) {
                ret = 2;
                StarRec_PAL_MutexSignal(job->mutex);
            } else if (job->output != 0) {
                StarRec_PAL_MutexSignal(job->mutex);
                ret = 10;
            } else {
                job->output = output;
                if (StarRec_PAL_SemaSignal(job->sema) != 0)
                    ret = 10;
                if (StarRec_PAL_MutexSignal(job->mutex) != 0)
                    ret = 10;
            }
        }
    }
    return ret;
}

