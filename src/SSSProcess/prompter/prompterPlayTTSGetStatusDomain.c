/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **inst,
                                const char **name) __asm__("FUN_080545d0");
int GCFStruct_CreateRespHeader(struct GCFStruct *gcf, struct GCFStruct **resp);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *key, const char **value);
int GCFStruct_GetInteger(struct GCFStruct *gcf, const char *key, int **value);
int prompterSetErrorAndSendResp(void *cdispatcher, struct GCFStruct *gcf, const char *name,
                                const char *value) __asm__("FUN_0805b004");

extern char s_08128744[], s_081287bc[], s_081288ac[], s_08128964[], s_08129a10[], s_0812b480[], s_0812b4c0[],
    s_0812b4f8[], s_0812b53c[], s_0812b578[], s_0812b5c0[], s_0812b5f8[], s_0812b63c[], s_0812b6a8[], s_0812b714[],
    s_0812b734[], s_0812b7a4[];

extern cha;

static inline int prompterSendPlayTTSGetStatusDomainResp(void *cdispatcher, struct GCFStruct *gcf, const char *status)
{
    int ret = 1;

    if (cdispatcher == 0) {
        ret = 6;
    } else if (gcf == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812b63c);
        ret = 6;
    } else if (status == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812b6a8);
        ret = 6;
    } else if (prompterSetErrorAndSendResp(cdispatcher, gcf, s_0812b714, status) != 1) {
        CDispatcher_SendError2Router(cdispatcher, s_0812b734);
        ret = 9;
    }
    return ret;
}

int prompterPlayTTSGetStatusDomain(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805cea0");

int prompterPlayTTSGetStatusDomain(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    struct GCFStruct *resp = 0;
    const char *name = 0;
    const char *domain = 0;
    int match = 0;
    int ret = 0;
    const char *status = s_08128744;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812b480);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812b4c0);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812b4c0);
            ret = 1;
        } else {
            if (GCFStruct_GetString(gcf, s_081287bc, &domain) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812b4f8);
            } else if (StarRec_PAL_strlen(domain) == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812b53c);
            } else if (prompterGetPrompterInstance(comp, domain, &inst, &name) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812b578);
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812b5c0);
            } else {
                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_081288ac);
                }
                if (inst->runningDomain != 0) {
                    if (StarRec_PAL_strcmp(inst->runningDomain, domain) == 0)
                        match = 1;
                }
                if (inst->running == 1 && match == 1)
                    status = s_08129a10;
                else
                    status = s_08128964;
                if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812b5f8);
                }
            }
            if (prompterSendPlayTTSGetStatusDomainResp(comp->cdispatcher, resp, status) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812b7a4);
                GCFStruct_FreeGCFStruct(resp);
                ret = 1;
            }
        }
    }
    return ret;
}
