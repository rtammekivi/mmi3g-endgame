/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **inst,
                                const char **name) __asm__("FUN_080545d0");
int GCFStruct_CreateRespHeader(struct GCFStruct *gcf, struct GCFStruct **resp);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *key, const char **value);
struct Prompt;
int prompterParsePromptParameter(struct GCFStruct *gcf, struct Prompt ***params,
                                 int *numParams) __asm__("FUN_08057034");
int prompterStartPrompterThread(struct PromptInst *inst, const char *conceptName, struct Prompt **params,
                                int numParams) __asm__("FUN_080574b0");
int prompterDisplayText(struct PromptInst *inst, const char *conceptName, struct Prompt **params, int numParams,
                        char **displayText) __asm__("FUN_08057708");
void prompterFreePrompts(struct Prompt **prompts, int count) __asm__("FUN_08054074");
int prompterSendPromptResp(struct GCFStruct *gcf, void *cdispatcher, const char *status, int selected,
                           const char *text) __asm__("FUN_0805e858");

int prompterPlayDomain(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805f968");

extern char s_08128744[], s_081287bc[], s_08128964[], s_08129a10[], s_0812e3ec[], s_0812f39c[], s_0812f3cc[],
    s_0812f3f8[], s_0812f42c[], s_0812f464[], s_0812f494[], s_0812f4d0[], s_0812f4f8[], s_0812f52c[], s_0812f564[],
    s_0812f56c[], s_0812f5a0[], s_0812f5ac[], s_0812f5dc[], s_0812f608[], s_0812f620[], s_0812f65c[], s_0812f668[],
    s_0812f6a8[], s_0812f6f4[], s_0812f71c[], s_0812f758[], s_0812f764[], s_0812f798[], s_0812f7dc[], s_0812f804[];

int prompterPlayDomain(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    struct GCFStruct *resp = 0;
    const char *concept = 0;
    const char *outputType = 0;
    const char *domain = 0;
    char *text = 0;
    const char *name = 0;
    struct Prompt **params = 0;
    int numParams = 0;
    const char *status = 0;
    int ret = 0;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812f39c);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812f3cc);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812f3f8);
            ret = 1;
        } else {
            if (GCFStruct_GetString(gcf, s_081287bc, &domain) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812f42c);
            } else if (StarRec_PAL_strlen(domain) == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812f464);
            } else if (prompterGetPrompterInstance(comp, domain, &inst, &name) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812f494);
                status = s_08128744;
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812f4d0);
                status = s_08128744;
            } else {
                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812f4f8);
                }
                if (inst->running == 1) {
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812f52c);
                    }
                    status = s_08129a10;
                } else {
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812f52c);
                    }
                    if (GCFStruct_GetIdentifier(gcf, s_0812f564, &concept) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812f56c);
                        status = s_08128744;
                    } else if (GCFStruct_GetIdentifier(gcf, s_0812f5a0, &outputType) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812f5ac);
                        status = s_08128744;
                    } else if (inst->otdLoaded == 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812f5dc);
                        status = s_0812f608;
                    } else if (prompterParsePromptParameter(gcf, &params, &numParams) != 1) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812f620);
                        status = s_08128744;
                    } else if (StarRec_PAL_strcmp(s_0812f65c, outputType) == 0) {
                        if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812f4f8);
                        }
                        if (inst->gcf != 0 || inst->runningDomain != 0 || inst->running == 1) {
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812f52c);
                            }
                            if (inst->gcf != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812f668);
                                status = s_08128744;
                            } else if (inst->runningDomain != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812f6a8);
                                status = s_08128744;
                            } else {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812f6f4);
                                status = s_08129a10;
                            }
                            prompterFreePrompts(params, numParams);
                        } else {
                            inst->running = 1;
                            inst->domainPromptRunning = 1;
                            inst->gcf = resp;
                            inst->runningDomain = name;
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812f52c);
                            }
                            if (prompterStartPrompterThread(inst, concept, params, numParams) != 1) {
                                inst->gcf = 0;
                                inst->runningDomain = 0;
                                status = s_08128744;
                                prompterFreePrompts(params, numParams);
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812f71c);
                                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812f4f8);
                                }
                                inst->running = 0;
                                inst->domainPromptRunning = 1;
                                if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812f52c);
                                }
                            }
                        }
                    } else if (StarRec_PAL_strcmp(s_0812f758, outputType) == 0) {
                        if (prompterDisplayText(inst, concept, params, numParams, &text) != 1) {
                            status = s_08128744;
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812f764);
                        } else if (prompterSendPromptResp(resp, comp->cdispatcher, s_08128964, 0, text) != 1) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812f798);
                            ret = 1;
                        }
                        resp = 0;
                        prompterFreePrompts(params, numParams);
                        if (text != 0) {
                            internStarRec_PAL_free(text);
                            text = 0;
                        }
                    } else {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812f7dc);
                        status = s_08128744;
                        resp = 0;
                        prompterFreePrompts(params, numParams);
                    }
                }
            }
            if (status != 0) {
                if (prompterSendPromptResp(resp, comp->cdispatcher, status, 0, s_0812e3ec) != 1) {
                    GCFStruct_FreeGCFStruct(resp);
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812f804);
                    ret = 1;
                }
                resp = 0;
            }
        }
    }
    return ret;
}
