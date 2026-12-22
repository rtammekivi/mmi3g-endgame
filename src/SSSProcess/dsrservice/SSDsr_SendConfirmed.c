/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

extern char s_081681e0[], s_081681f8[], s_08168244[], s_0816825c[];

int SSDsr_SendConfirmed(struct SSDsr *handle)
{
    struct SSDsr *dsr;

    if (handle == 0)
        return 0;
    dsr = handle;
    StarRec_PAL_MutexWait(dsr->eventLock);
    if (dsr->confirmed == 0) {
        dsr->confirmed = 1;
        if (dsr->detected == 0) {
            dsr->detected = 1;
            if (SSDsr_SendEvent2Router(dsr, s_081681e0) != 1) {
                dsr->detected = 0;
                CDispatcher_SendError2Router(dsr->router,
                    s_081681f8);
                StarRec_PAL_MutexSignal(dsr->eventLock);
                return 0;
            }
        }
        if (SSDsr_SendEvent2Router(dsr, s_08168244) != 1) {
            dsr->confirmed = 0;
            CDispatcher_SendError2Router(dsr->router,
                s_0816825c);
            StarRec_PAL_MutexSignal(dsr->eventLock);
            return 0;
        }
    }
    StarRec_PAL_MutexSignal(dsr->eventLock);
    return 1;
}

