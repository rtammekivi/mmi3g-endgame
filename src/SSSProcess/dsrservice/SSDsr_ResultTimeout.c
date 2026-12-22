/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

extern char s_08169ab8[];

int SSDsr_ResultTimeout(void *timer, struct SSDsr *dsr)
{
    int ret = -1;

    if (dsr != 0 && dsr->router != 0) {
        if (timer == 0)
            CDispatcher_SendError2Router(dsr->router, s_08169ab8);
        else
            ret = SSDsr_CallWhenIdle(dsr, SSDsr_HandleTimeout, dsr) == 1 ? 0 : -1;
    }
    return ret;
}

