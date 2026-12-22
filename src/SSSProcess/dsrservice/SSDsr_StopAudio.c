/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int SSDsr_StopAudio(struct SSDsr *dsr)
{
    int ret = 0;

    if (dsr == 0 || dsr->audioLock == 0 || dsr->f4 == 0 || dsr->audio == 0 || dsr->audio->control == 0
        || StarRec_PAL_MutexWait(dsr->audioLock) != 0) {
        ret = DSR_ERROR;
    } else {
        if (dsr->audioState == 1) {
            if (dsr->audio->control(dsr->audio, 2, 0) != 0)
                ret = DSR_ERROR;
            else
                dsr->audioState = 0;
        }
        StarRec_PAL_MutexSignal(dsr->audioLock);
    }
    return ret;
}

