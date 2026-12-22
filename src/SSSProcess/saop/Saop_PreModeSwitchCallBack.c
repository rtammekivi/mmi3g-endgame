/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

extern char s_081550b4[], s_08155130[];

void Saop_PreModeSwitchCallBack(struct SaopSvcComp *comp, const char *mode)
{
    int err;

    if (comp == 0 || mode == 0)
        return;
    err = SaopCore_PrepareModeSwitch(comp->core, mode, comp->channel);
    if (err != 0) {
        if (err == 6)
            return;
        if (err == 5)
            CDispatcher_SendInfo2Router(comp->cdispatcher, s_081550b4);
        else
            CDispatcher_SendError2Router(comp->cdispatcher, s_08155130);
    }
}
