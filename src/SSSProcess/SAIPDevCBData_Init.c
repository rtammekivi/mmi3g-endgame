/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SAIPDevCBData_Init(struct SAIPDevCBData **out, const char *id, void *f36, void *trace, int f48, int f72,
                       int instId) __asm__("FUN_080f8ed8");
int SAIPDevCBData_DeInit(struct SAIPDevCBData **pd) __asm__("FUN_080f8df4");

int SAIPDevCBData_Init(struct SAIPDevCBData **out, const char *id, void *f36, void *trace, int f48, int f72,
                       int instId)
{
    int ret = 1;
    struct SAIPDevCBData *d;

    if (out == 0)
        ret = 4;
    else if (f36 == 0)
        ret = 4;
    else if (trace == 0)
        ret = 4;
    else if (id == 0)
        ret = 4;
    else if (f48 == 0)
        ret = 4;
    else if (f72 == 0)
        ret = 4;
    else {
        d = internStarRec_PAL_calloc(1, sizeof(*d));
        if (d == 0)
            ret = 2;
        else {
            d->captureMode = 0;
            d->f36 = 0;
            d->f64 = 0;
            d->paco = 0;
            d->channelCnt = 0;
            d->bufferSize = 0;
            d->frameSize = 0;
            d->sampleRate = 0;
            d->srcList = 0;
            d->flags = 0;
            d->demuxBuf = 0;
            d->f60 = 0;
            d->sampleSize = 0;
            d->type = 1;
            d->f40 = f36;
            d->trace = trace;
            d->id = id;
            d->f48 = f48;
            d->f72 = f72;
            d->instId = instId;
        }
        if (ret != 1)
            SAIPDevCBData_DeInit(&d);
        *out = d;
    }
    return ret;
}
