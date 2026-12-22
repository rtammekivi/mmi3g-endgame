/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **inst,
                                const char **name) __asm__("FUN_080545d0");
int GCFStruct_CreateRespHeader(struct GCFStruct *gcf, struct GCFStruct **resp);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *key, const char **value);
int prompterPlay_StartPrompterThread(struct PromptInst *inst, unsigned int id, const char *data, unsigned int len,
                                     struct GCFStruct *gcf) __asm__("FUN_08056e98");
int prompterSendPlayVoiceMemoResp(struct GCFStruct *gcf, void *cdispatcher, const char *status) __asm__("FUN_0805c140");

int prompterPlayVoiceMemo(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805c1ac");

extern char s_08128744[], s_08129a10[], s_0812a05c[], s_0812a090[], s_0812a0bc[], s_0812a0f0[], s_0812a12c[],
    s_0812a158[], s_0812a190[], s_0812a1c8[], s_0812a1d8[], s_0812a214[], s_0812a258[], s_0812a2a8[], s_0812a2d4[],
    s_0812a318[];

extern char s_0811e534[];

int prompterPlayVoiceMemo(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    struct GCFStruct *resp = 0;
    const char *domain = 0;
    const char *memo = 0;
    const char *status = 0;
    int ret = 0;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812a05c);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812a090);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812a0bc);
            ret = 1;
        } else {
            if (prompterGetPrompterInstance(comp, s_0811e534, &inst, &domain) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a0f0);
                status = s_08128744;
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a12c);
                status = s_08128744;
            } else {
                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812a158);
                }
                if (inst->running == 1) {
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812a190);
                    }
                    status = s_08129a10;
                } else {
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812a190);
                    }
                    if (GCFStruct_GetString(gcf, s_0812a1c8, &memo) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812a1d8);
                        status = s_08128744;
                    } else {
                        if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812a158);
                        }
                        if (inst->gcf != 0 || inst->runningDomain != 0 || inst->running == 1) {
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a190);
                            }
                            if (inst->gcf != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a214);
                                status = s_08128744;
                            } else if (inst->runningDomain != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a258);
                                status = s_08128744;
                            } else {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a2a8);
                                status = s_08129a10;
                            }
                        } else {
                            inst->running = 1;
                            inst->gcf = resp;
                            inst->runningDomain = domain;
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a190);
                            }
                            if (prompterPlay_StartPrompterThread(inst, 4, memo, StarRec_PAL_strlen(memo) + 1, 0) != 1) {
                                inst->gcf = 0;
                                inst->runningDomain = 0;
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a2d4);
                                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812a158);
                                }
                                inst->running = 0;
                                if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812a190);
                                }
                                status = s_08128744;
                            }
                        }
                    }
                }
            }
            if (status != 0) {
                if (prompterSendPlayVoiceMemoResp(resp, comp->cdispatcher, status) != 1) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812a318);
                    GCFStruct_FreeGCFStruct(resp);
                    ret = 1;
                }
            }
            resp = 0;
        }
    }
    return ret;
}
