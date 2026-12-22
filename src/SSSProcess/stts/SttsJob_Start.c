/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int SttsJob_Start(struct SttsJob *handle, void *output, void *callback, void *arg)
{
    int ret = 0;
    struct SttsJob *job = handle;

    if (job == 0 || output == 0) {
        ret = 1;
    } else if (callback == 0 || arg == 0) {
        ret = 1;
    } else if (job->kind != 1) {
        ret = 10;
    } else if (StarRec_PAL_MutexWait(job->mutex) != 0) {
        ret = 10;
    } else {
        if (job->state != 0 || job->owner == 0) {
            ret = 2;
        } else {
            job->output = output;
            job->callback = callback;
            job->arg = arg;
            job->state = 1;
        }
        if (StarRec_PAL_MutexSignal(job->mutex) != 0)
            ret = 10;
    }
    return ret;
}

