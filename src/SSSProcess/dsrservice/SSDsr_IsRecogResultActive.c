/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

extern char s_08167ff4[], s_08168038[], s_08168070[], s_081680c4[], s_081680f4[];

int SSDsr_IsRecogResultActive(struct SSDsr *dsr, int *active)
{
    int value;

    if (dsr == 0)
        return DSR_ERROR;
    if (active == 0)
        return DSR_ERROR;
    if (StarRec_PAL_MutexWait(dsr->lock) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_08167ff4, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08168038);
    }
    if (dsr->resultState >= 1 && dsr->resultState <= 3) {
        if (SSDsr_SetErrorMsg(dsr,
                s_08168070, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_081680c4);
        value = 1;
    } else {
        value = 0;
    }
    *active = value;
    if (StarRec_PAL_MutexSignal(dsr->lock) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_081680f4, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_08168038);
    }
    return 0;
}

