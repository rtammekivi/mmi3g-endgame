/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "amxsvccomp.h"

int AmxSvcComp_RemoveOutputChannel(struct AmxSvcComp *comp, void *channel) __asm__("FUN_0806fad0");

extern char s_08141a7c[], s_08141ac4[];

int AmxSvcComp_RemoveOutputChannel(struct AmxSvcComp *comp, void *channel)
{
    int ret = 1;

    if (comp == 0) {
        ret = 1;
    } else if (channel == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08141a7c);
        ret = 1;
    } else {
        ret = AudioMatrix_RemoveOutputChannel(comp->matrix, channel);
        if (ret != 0)
            CDispatcher_SendError2Router(comp->cdispatcher, s_08141ac4);
    }
    return ret;
}
