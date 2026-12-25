/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

extern char s_081557c8[], s_081557f0[], s_0815583c[], s_08155890[];

int Saop_Reset_Handler(void *data, void *msg)
{
    int ret = 0;
    void *amxMsg = 0;
    struct SaopSvcComp *comp = 0;

    if (data == 0)
        ret = 1;
    else {
    comp = data;
    if (msg == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081557c8);
        ret = 1;
    } else if (comp->channel != 0) {
        if (comp->channel->getMsg(comp->channel, 6, &amxMsg, 0) != 0)
            CDispatcher_SendError2Router(comp->cdispatcher, s_081557f0);
        else if (comp->channel->sendMsg(comp->channel, amxMsg, 100) != 0)
            CDispatcher_SendError2Router(comp->cdispatcher, s_0815583c);
        else if (StarRec_PAL_SemaWait(comp->resetSema) != 0)
            CDispatcher_SendError2Router(comp->cdispatcher, s_08155890);
    }
    }
    return ret;
}
