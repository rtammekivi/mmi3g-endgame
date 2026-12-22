/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

extern char s_081695d4[], s_081680c4[], s_08168070[], s_08169600[], s_08169628[], s_0816965c[];

int DSR_GetRecogResult(struct SSDsr *dsr)
{
    if (dsr == 0)
        return DSR_ERROR;
    if (StarRec_PAL_MutexWait(dsr->lock) != 0) {
        if (SSDsr_SetErrorMsg(dsr, s_081695d4, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_081680c4);
        return DSR_ERROR;
    }
    if (dsr->resultState >= 1 && dsr->resultState <= 3) {
        if (SSDsr_SetErrorMsg(dsr, s_08168070, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_081680c4);
        StarRec_PAL_MutexSignal(dsr->lock);
        return DSR_ERROR;
    }
    if (dsr->started != 0) {
        if (dsr->resultState != 4) {
            if (dsr->started == 2) {
                dsr->resultState = 1;
                dsr->started = 0;
                if (StarRec_PAL_SemaSignal(dsr->sema) != 0) {
                    if (SSDsr_SetErrorMsg(dsr, s_08169600, 0) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_081680c4);
                    StarRec_PAL_MutexSignal(dsr->lock);
                    return DSR_ERROR;
                }
            } else {
                if (dsr->f200[1] == 0 && SSDsr_SetTimer(dsr, SSDsr_ResultTimeout, dsr) != 0) {
                    if (SSDsr_SetErrorMsg(dsr, s_08169628, 0) != 1)
                        CDispatcher_SendError2Router(dsr->router, s_081680c4);
                    StarRec_PAL_MutexSignal(dsr->lock);
                    return DSR_ERROR;
                }
                dsr->resultState = 1;
            }
        }
    } else {
        if (SSDsr_SetErrorMsg(dsr, s_0816965c, 0) != 1)
            CDispatcher_SendError2Router(dsr->router, s_081680c4);
        StarRec_PAL_MutexSignal(dsr->lock);
        return DSR_ERROR;
    }
    StarRec_PAL_MutexSignal(dsr->lock);
    return 0;
}
