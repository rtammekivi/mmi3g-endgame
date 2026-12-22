/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saop.h"

int SaopSvcComp_Destroy(struct SaopSvcComp **pcomp)
{
    int ret = 0;
    struct SaopSvcComp *comp;
    void *msg = 0;
    int result = 0;

    if (pcomp == 0 || *pcomp == 0)
        ret = 1;
    else {
        comp = *pcomp;
        if (comp->thread != 0) {
            if (comp->channel != 0 && comp->channel->getMsg(comp->channel, 7, &msg, 0) == 0)
                comp->channel->sendMsg(comp->channel, msg, 100);
            StarRec_PAL_ThreadWait(comp->thread, &result);
            StarRec_PAL_ThreadDeInit(&comp->thread);
        }
        if (comp->core != 0)
            SaopCore_Destroy(&comp->core);
        if (comp->channel != 0) {
            comp->channel->stateChanged(comp->channel, 0, 0, 0, 1);
            AmxSvcComp_RemoveOutputChannel(comp->matrix, comp->channel);
        }
        if (comp->resetSema != 0)
            StarRec_PAL_SemaDeInit(&comp->resetSema);
        if (comp->id != 0)
            dynstring_deInit(&comp->id);
        if (comp->name != 0)
            dynstring_deInit(&comp->name);
        if (comp->dbg != 0)
            SaopDbgInfo_Destroy(&comp->dbg);
        internStarRec_PAL_free(comp);
        comp = 0;
        *pcomp = comp;
    }
    return ret;
}
