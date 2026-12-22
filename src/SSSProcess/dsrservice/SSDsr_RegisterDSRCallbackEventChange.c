/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

extern char s_08166664[], s_081666c8[], s_08166728[], s_08166778[], s_081667c8[], s_08166828[], s_08166888[];

int SSDsr_RegisterDSRCallbackEventChange(struct SSDsr *dsr, void *call, void *arg)
{
    int ret = 0;

    if (dsr == 0) {
        ret = DSR_ERROR;
    } else if (dsr->router != 0) {
        if (dsr->audioLock == 0) {
            CDispatcher_SendError2Router(dsr->router, s_08166664);
            ret = DSR_ERROR;
        } else if (dsr->handle < 0) {
            CDispatcher_SendError2Router(dsr->router, s_081666c8);
            ret = DSR_ERROR;
        } else if (call == 0) {
            CDispatcher_SendError2Router(dsr->router, s_08166728);
            ret = DSR_ERROR;
        } else {
            if (StarRec_PAL_MutexWait(dsr->audioLock) != 0)
                CDispatcher_SendError2Router(dsr->router, s_08166778);
            if (DsrF_RegisterCallbackEx(dsr->handle, 0, 0, 0) != 0) {
                CDispatcher_SendError2Router(dsr->router, s_081667c8);
            } else if (DsrF_RegisterCallbackEx(dsr->handle, 0, call, arg) != 0) {
                CDispatcher_SendError2Router(dsr->router, s_08166828);
                ret = DSR_ERROR;
            }
            if (StarRec_PAL_MutexSignal(dsr->audioLock) != 0)
                CDispatcher_SendError2Router(dsr->router, s_08166888);
        }
    }
    return ret;
}
