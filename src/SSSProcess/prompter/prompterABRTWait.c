/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterSendPlayTTSWaitDomainResp(struct GCFStruct *gcf, void *cdispatcher,
                                      const char *status) __asm__("FUN_0805b098");

extern char s_081289e8[], s_08128a18[], s_08128a40[], s_08128aa0[], s_08128ae0[], s_08128b28[], s_08128b68[],
    s_08128bac[], s_08128bfc[], s_08128c38[], s_08128c64[], s_08128c98[], s_08128cac[], s_08128cec[];

static inline int prompterGetPromptInst4ABRTWait(struct PromptComp *comp, struct GCFStruct *gcf,
                                                 struct PromptInst **pinst)
{
    struct PromptInst *inst = 0;
    int empty = 0;
    int found = 0;
    int ret = 1;
    int rc;

    if (comp->instances == 0) {
        ret = 6;
        CDispatcher_SendError2Router(comp->cdispatcher, s_08128a40);
    } else if (StarRec_LL_isEmpty(comp->instances, &empty) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08128aa0);
        ret = 9;
    } else if (empty == 1) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08128ae0);
        ret = 9;
    } else if (StarRec_LL_getFirst(comp->instances, &inst) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08128b28);
        ret = 9;
    } else if (inst == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08128b68);
        ret = 9;
    } else {
        while (inst != 0) {
            if (inst->waitRespGcf != 0 && inst->waitRespGcf->dst[0] != 0 && gcf->src[0] != 0 &&
                inst->waitRespGcf->id == gcf->id &&
                StarRec_PAL_strcmp(inst->waitRespGcf->dst[0], gcf->src[0]) == 0) {
                found = 1;
                *pinst = inst;
                inst = 0;
            }
            if (found == 0 && ret == 1) {
                inst = 0;
                rc = StarRec_LL_getNext(comp->instances, &inst);
                if (rc != 0 && rc != 3) {
                    ret = 9;
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08128bac);
                    inst = 0;
                }
            }
        }
    }
    return ret;
}

int prompterABRTWait(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805b2dc");

int prompterABRTWait(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    int ret = 0;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_081289e8);
            ret = 1;
        } else if (gcf->type != 3) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08128a18);
            ret = 1;
        } else if (prompterGetPromptInst4ABRTWait(comp, gcf, &inst) != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08128bfc);
            ret = 1;
        } else if (inst == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08128c38);
        } else {
            if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08128c64);
            }
            if (inst->waitPending == 1 && inst->aborted == 0 && inst->f252 == 0 && inst->shutdownRunning == 0) {
                if (inst->waitRespGcf != 0) {
                    if (prompterSendPlayTTSWaitDomainResp(inst->waitRespGcf, comp->cdispatcher, s_08128c98) != 1) {
                        ret = 1;
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08128cac);
                        GCFStruct_FreeGCFStruct(inst->waitRespGcf);
                    }
                }
                inst->waitPending = 0;
                inst->waitRespGcf = 0;
                if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08128cec);
                }
            } else {
                if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08128cec);
                }
            }
        }
    }
    return ret;
}
