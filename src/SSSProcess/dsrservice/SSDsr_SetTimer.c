/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

typedef int (*SSDsrTimerCall)(void *timer, struct SSDsr *dsr);

int SSDsr_SetTimer(struct SSDsr *dsr, void *call, void *arg)
{
    int ret = 0;
    int start = 0;

    if (dsr == 0 || dsr->timer == 0 || dsr->timerLock == 0) {
        ret = 3;
    } else {
        if ((SSDsrTimerCall)call == 0 && arg == 0)
            start = 0;
        else if ((SSDsrTimerCall)call != 0 && arg != 0)
            start = 1;
        else
            ret = 3;
        if (ret == 0) {
            if (StarRec_PAL_MutexWait(dsr->timerLock) != 0) {
                ret = 3;
            } else {
                if (start == 1) {
                    if (dsr->timerStarted > 0) {
                        ret = 3;
                    } else {
                        if (dsr->busy == 1)
                            dsr->busy = 0;
                        if (StarRec_PAL_TimerStart(dsr->timer, 3000, call, arg, &dsr->timerStarted) != 0)
                            ret = 3;
                    }
                } else {
                    if (dsr->timerStarted > 0) {
                        if (StarRec_PAL_TimerStop(dsr->timer, dsr->timerStarted) == 0)
                            dsr->timerStarted = 0;
                    } else {
                        ret = 3;
                    }
                }
                if (StarRec_PAL_MutexSignal(dsr->timerLock) != 0)
                    ret = 3;
            }
        }
    }
    return ret;
}
