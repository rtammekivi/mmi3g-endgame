/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gcfgdm.h"

struct GdmPending {
    int id;
    void *data;
    int timeout;
    struct GdmPending *next;
};

void internStarRec_PAL_free(void *p);
int StarRec_PAL_MutexDeInit(void **mutex);
int StarRec_PAL_TimerStop(void *timer, int id);
int StarRec_PAL_TimerDeInit(void **timer);
int StarRec_PAL_TimerUninitializeTiming(void);
int GCFParse_DeInit(void **parser);
int StarRec_PAL_ThreadDeInit(void **thread);
int MsgQueue_DeInit(void **queue);
int GcfGdmData_ClearParams(struct GdmData *d) __asm__("FUN_0804d9c0");
int GDM_Free(int *handle) __asm__("FUN_08050070");

int GcfGdmData_Free(struct GdmData **pd) __asm__("FUN_0804deb4");

int GcfGdmData_Free(struct GdmData **pd)
{
    int ret = 0;
    int errParse = 0;
    int errThread = 0;
    int errQueue = 0;
    int errGdm = 0;
    int errParams = 0;
    int errTiming;
    int errMutex;
    struct GdmData *d;
    struct GdmPending *p;
    struct GdmPending *next;

    if (pd == 0 || *pd == 0) {
        ret = 1;
    } else {
        StarRec_PAL_MutexWait((*pd)->mutex);
        d = *pd;
        *pd = 0;
        p = d->f68;
        while (p != 0) {
            next = p;
            p = p->next;
            if (next->data != 0) {
                internStarRec_PAL_free(next->data);
                next->data = 0;
            }
            internStarRec_PAL_free(next);
        }
        if (d->f64 != 0) {
            internStarRec_PAL_free(d->f64);
            d->f64 = 0;
        }
        if (d->f56 != 0) {
            if (d->f60 > 0)
                StarRec_PAL_TimerStop(d->f56, d->f60);
            StarRec_PAL_TimerDeInit(&d->f56);
        }
        errTiming = StarRec_PAL_TimerUninitializeTiming();
        if (d->parser != 0)
            errParse = GCFParse_DeInit(&d->parser);
        if (d->f52 != 0)
            errParse = GCFParse_DeInit(&d->f52);
        if (d->thread != 0)
            errThread = StarRec_PAL_ThreadDeInit(&d->thread);
        if (d->queue != 0)
            errQueue = MsgQueue_DeInit(&d->queue);
        if (d->replyQueue != 0)
            errQueue = MsgQueue_DeInit(&d->replyQueue);
        if (d->params != 0) {
            errParams = GcfGdmData_ClearParams(d);
            internStarRec_PAL_free(d->params);
            d->params = 0;
        }
        if (d->handle != 0)
            errGdm = GDM_Free(&d->handle);
        errMutex = StarRec_PAL_MutexDeInit(&d->mutex);
        internStarRec_PAL_free(d);
        if ((errMutex | errTiming | errParse | errThread | errQueue | errGdm | errParams) != 0)
            ret = 1;
    }
    return ret;
}
