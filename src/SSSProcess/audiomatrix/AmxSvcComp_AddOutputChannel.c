/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "amxsvccomp.h"

int AmxSvcComp_AddOutputChannel(struct AmxSvcComp *comp, const char *name, int depth,
                                void **channel) __asm__("FUN_0806fa5c");

extern char s_08141964[], s_081419a8[], s_081419f0[], s_08141a34[];

int AmxSvcComp_AddOutputChannel(struct AmxSvcComp *comp, const char *name, int depth, void **channel)
{
    int ret = 0;

    if (comp == 0) {
        ret = 1;
    } else if (name == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08141964);
        ret = 1;
    } else if (depth == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081419a8);
        ret = 1;
    } else if (channel == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081419f0);
        ret = 1;
    } else {
        ret = AudioMatrix_AddOutputChannel(comp->matrix, name, depth, channel);
        if (ret != 0)
            CDispatcher_SendError2Router(comp->cdispatcher, s_08141a34);
    }
    return ret;
}
