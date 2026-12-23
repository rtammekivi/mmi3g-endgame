/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

int STTS_Release(struct Stts *stts, void *owner) __asm__("FUN_080dd3bc");
int SttsJob_Free(struct SttsJob **ref) __asm__("FUN_080dcac8");

extern int d_0817f9ec;

int SttsJob_Free(struct SttsJob **ref)
{
    int ret = 0;
    int status = 0;
    struct SttsJob *job;

    if (ref == 0 || *ref == 0) {
        ret = 1;
    } else {
        job = *ref;
        if (StarRec_PAL_MutexWait(job->mutex) != 0) {
            ret = 10;
        } else {
            if (job->state != 0) {
                ret = 2;
            } else {
                job->state = 5;
                if (job->kind == 1) {
                    if (MsgQueue_SendMsg(job->queue, 0, 0) != 0)
                        ret = 10;
                    else if (StarRec_PAL_SemaSignal(job->sema) != 0)
                        ret = 10;
                }
            }
            if (StarRec_PAL_MutexSignal(job->mutex) != 0)
                ret = 10;
        }
        if (ret == 0) {
            if (StarRec_PAL_ThreadWait(job->thread, &status) != 0 || StarRec_PAL_ThreadDeInit(&job->thread) != 0) {
                ret = 10;
            } else if (job->owner != 0) {
                if (STTS_Release(d_0817f9f0, job->owner) != 0)
                    ret = 10;
                else
                    d_0817f9ec--;
            }
            if (ret == 0) {
                if (d_0817f9ec == 0 && d_0817f9f0 != 0) {
                    if (STTS_FreeEngine((struct SttsEngine *)d_0817f9f0) != 0)
                        ret = 10;
                    d_0817f9f0 = 0;
                }
                if (MsgQueue_DeInit(&job->queue) != 0 || StarRec_PAL_SemaDeInit(&job->sema) != 0 ||
                    StarRec_PAL_MutexDeInit(&job->mutex) != 0 || StarRec_PAL_MutexDeInit(&job->textMutex) != 0 ||
                    StarRec_PAL_SemaDeInit(&job->textSema) != 0 || StarRec_PAL_MutexDeInit(&job->dataMutex) != 0) {
                    ret = 10;
                } else {
                    if (job->data != 0)
                        internStarRec_PAL_free(job->data);
                    if (job->doneSema != 0)
                        StarRec_PAL_SemaDeInit(&job->doneSema);
                    if (job->text != 0) {
                        internStarRec_PAL_free(job->text);
                        job->text = 0;
                    }
                    if (job->voice != 0) {
                        internStarRec_PAL_free(job->voice);
                        job->voice = 0;
                    }
                    internStarRec_PAL_free(job);
                    *ref = 0;
                }
            }
        }
    }
    return ret;
}
