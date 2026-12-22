/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "amxsvccomp.h"

int AmxSvcComp_AddExOutputChannel(struct AmxSvcComp *comp, const char *name, void *received, void *arg,
                                  void **channel) __asm__("FUN_0806fb24");

extern char s_08141b10[], s_08141b54[], s_08141b9c[], s_08141be0[], s_08141c28[];

int AmxSvcComp_AddExOutputChannel(struct AmxSvcComp *comp, const char *name, void *received, void *arg, void **channel)
{
    int ret = 0;

    if (comp == 0) {
        ret = 1;
    } else if (name == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08141b10);
        ret = 1;
    } else if (*name == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08141b54);
        ret = 1;
    } else if (received == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08141b9c);
        ret = 1;
    } else if (channel == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08141be0);
        ret = 1;
    } else {
        ret = AudioMatrix_AddExOutputChannel(comp->matrix, name, received, arg, channel);
        if (ret != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08141c28);
            ret = 1;
        }
    }
    return ret;
}
