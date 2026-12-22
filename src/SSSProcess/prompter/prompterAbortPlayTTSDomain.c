/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **inst,
                                const char **name) __asm__("FUN_080545d0");
int GCFStruct_CreateRespHeader(struct GCFStruct *gcf, struct GCFStruct **resp);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *key, const char **value);
int prompterAbort(struct PromptInst *inst) __asm__("FUN_0805614c");
int prompterSendAbortPlayTTSDomainResp(struct GCFStruct *gcf, void *cdispatcher,
                                       const char *status) __asm__("FUN_0805b538");

int prompterAbortPlayTTSDomain(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805b870");

extern char s_08128744[], s_081287bc[], s_08128964[], s_081293ac[], s_081293e8[], s_0812941c[], s_0812944c[],
    s_0812948c[], s_081294c4[], s_081294d0[], s_08129518[], s_0812955c[], s_08129590[], s_081295cc[], s_08129600[],
    s_08129644[], s_08129684[];

extern cha;

int prompterAbortPlayTTSDomain(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    struct GCFStruct *resp = 0;
    const char *name = 0;
    const char *domain = 0;
    const char *mode = 0;
    int ret = 0;
    int send = 1;
    const char *status = s_08128744;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_081293ac);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_081293e8);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812941c);
            ret = 1;
        } else {
            if (GCFStruct_GetString(gcf, s_081287bc, &domain) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812944c);
            } else if (StarRec_PAL_strlen(domain) == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812948c);
            } else if (GCFStruct_GetIdentifier(gcf, s_081294c4, &mode) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_081294d0);
            } else if (prompterGetPrompterInstance(comp, domain, &inst, &name) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08129518);
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812955c);
            } else {
                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08129590);
                }
                if (inst->running == 1 && inst->aborted == 0 && inst->f252 == 0 && inst->shutdownRunning == 0) {
                    if (inst->runningDomain != 0 && StarRec_PAL_strcmp(inst->runningDomain, domain) == 0) {
                    if (prompterAbort(inst) != 1) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_081295cc);
                    } else if (inst->abortRespGcf != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08129600);
                    } else {
                        inst->abortRespGcf = resp;
                        send = 0;
                    }
                    } else {
                        status = s_08128964;
                    }
                } else {
                    status = s_08128964;
                }
                if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08129644);
                }
            }
            if (send == 1) {
                if (prompterSendAbortPlayTTSDomainResp(resp, comp->cdispatcher, status) != 1) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08129684);
                    GCFStruct_FreeGCFStruct(resp);
                    ret = 1;
                }
            }
        }
    }
    return ret;
}
