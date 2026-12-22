/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "amxsvccomp.h"

int AmxSvcComp_DeInit(struct AmxSvcComp **pcomp) __asm__("FUN_0806fc34");

extern char s_08141d54[], s_08141d8c[], s_08141dc4[], s_08141df8[], s_08141e38[];

int AmxSvcComp_DeInit(struct AmxSvcComp **pcomp)
{
    int ret = 0;
    struct AmxSvcComp *comp = 0;

    if (pcomp == 0 || *pcomp == 0) {
        ret = 1;
    } else {
        comp = *pcomp;
        if (StarRec_PAL_MutexWait(comp->mutex) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08141d54);
            ret = 1;
        } else if (AudioMatrix_StopMatrix(comp->matrix) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08141d8c);
            ret = 1;
        } else if (AudioMatrix_DeInit(&comp->matrix) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08141dc4);
            ret = 1;
        } else {
            sAmxSvcComp_FreeModeData(&comp->modeData);
            if (sAmxSvcComp_FreeMultiModeList(comp) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08141df8);
                ret = 1;
            } else if (StarRec_PAL_MutexDeInit(&comp->mutex) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08141e38);
                ret = 1;
            } else {
                internStarRec_PAL_free(comp);
                *pcomp = 0;
            }
        }
    }
    return ret;
}
