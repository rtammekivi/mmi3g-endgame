/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

extern char s_08168184[], s_08168198[];

int SSDsr_SendClosed(struct SSDsr *handle)
{
    struct SSDsr *dsr;

    if (handle == 0)
        return 0;
    dsr = handle;
    StarRec_PAL_MutexWait(dsr->eventLock);
    if (dsr->closed == 0) {
        dsr->closed = 1;
        if (SSDsr_SendEvent2Router(dsr, s_08168184) != 1) {
            dsr->closed = 0;
            CDispatcher_SendError2Router(dsr->router,
                s_08168198);
            StarRec_PAL_MutexSignal(dsr->eventLock);
            return 0;
        }
    }
    dsr->confirmed = 0;
    dsr->detected = 0;
    dsr->closed = 0;
    StarRec_PAL_MutexSignal(dsr->eventLock);
    return 1;
}

