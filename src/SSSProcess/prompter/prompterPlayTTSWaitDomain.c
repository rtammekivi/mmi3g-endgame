/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int GCFStruct_CreateRespHeader(struct GCFStruct *gcf, struct GCFStruct **resp);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *key, const char **value);
int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **inst,
                                struct PromptDomain **elem) __asm__("FUN_080545d0");
int prompterSendPlayTTSWaitDomainResp(struct GCFStruct *gcf, void *cdispatcher,
                                      const char *status) __asm__("FUN_0805b098");

int prompterPlayTTSWaitDomain(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805b104");

extern char s_08128744[], s_08128754[], s_0812878c[], s_081287bc[], s_081287c4[], s_08128804[], s_08128838[],
    s_08128878[], s_081288ac[], s_081288ec[], s_08128920[], s_08128964[], s_08128970[], s_081289ac[];

extern cha;

int prompterPlayTTSWaitDomain(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    struct GCFStruct *resp = 0;
    struct PromptDomain *elem = 0;
    const char *domain = 0;
    int ret = 0;
    int match = 1;
    int send = 1;
    const char *status = s_08128744;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08128754);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812878c);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812878c);
            ret = 1;
        } else {
            if (GCFStruct_GetString(gcf, s_081287bc, &domain) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_081287c4);
            } else if (StarRec_PAL_strlen(domain) == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08128804);
            } else if (prompterGetPrompterInstance(comp, domain, &inst, &elem) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08128838);
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08128878);
            } else {
                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_081288ac);
                }
                if (inst->runningDomain != 0) {
                    if (StarRec_PAL_strcmp(inst->runningDomain, domain) != 0)
                        match = 0;
                } else {
                    match = 0;
                }
                if (inst->running == 1 && match == 1) {
                    if (inst->waitPending == 1) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_081288ec);
                    } else if (inst->waitRespGcf != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08128920);
                    } else {
                        inst->waitRespGcf = resp;
                        resp = 0;
                        inst->waitPending = 1;
                        send = 0;
                    }
                } else {
                    status = s_08128964;
                }
                if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08128970);
                }
            }
            if (send == 1) {
                if (prompterSendPlayTTSWaitDomainResp(resp, comp->cdispatcher, status) != 1) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_081289ac);
                    GCFStruct_FreeGCFStruct(resp);
                    ret = 1;
                }
            }
        }
    }
    return ret;
}
