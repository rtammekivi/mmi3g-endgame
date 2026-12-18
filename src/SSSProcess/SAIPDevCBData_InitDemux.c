/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

int SAIPDevCBData_InitDemux(struct SAIPDevCBData *d, void *x) __asm__("FUN_080f9328");

int SAIPDevCBData_InitDemux(struct SAIPDevCBData *d, void *x)
{
    int ret = 1;

    if (d == 0 || x == 0)
        ret = 4;
    else if (d->channelCnt > 1 && d->captureMode == 0) {
        d->demuxBuf = internStarRec_PAL_calloc(d->channelCnt * d->frameSize, 2);
        if (d->demuxBuf == 0)
            ret = 2;
    }
    return ret;
}
