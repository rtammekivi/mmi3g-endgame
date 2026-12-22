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

int prompterPlay(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805fdbc");

extern char s_08128744[], s_08128964[], s_08129a10[], s_0812e3ec[], s_0812f564[], s_0812f5a0[], s_0812f608[],
    s_0812f65c[], s_0812f758[], s_0812f838[], s_0812f864[], s_0812f888[], s_0812f8b4[], s_0812f8e8[], s_0812f90c[],
    s_0812f93c[], s_0812f96c[], s_0812f998[], s_0812f9c4[], s_0812f9ec[], s_0812fa20[], s_0812fa5c[], s_0812faa4[],
    s_0812fac8[], s_0812fafc[], s_0812fb28[], s_0812fb64[], s_0812fb88[];

extern char s_0811e534[];

int prompterPlay(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    struct GCFStruct *resp = 0;
    const char *concept = 0;
    const char *outputType = 0;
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
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812f838);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812f864);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812f888);
            ret = 1;
        } else {
            if (prompterGetPrompterInstance(comp, s_0811e534, &inst, &name) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812f8b4);
                status = s_08128744;
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812f8e8);
                status = s_08128744;
            } else {
                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812f90c);
                }
                if (inst->running == 1) {
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812f93c);
                    }
                    status = s_08129a10;
                } else {
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812f93c);
                    }
                    if (GCFStruct_GetIdentifier(gcf, s_0812f564, &concept) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812f96c);
                        status = s_08128744;
                    } else if (GCFStruct_GetIdentifier(gcf, s_0812f5a0, &outputType) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812f998);
                        status = s_08128744;
                    } else if (inst->otdLoaded == 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812f9c4);
                        status = s_0812f608;
                    } else if (prompterParsePromptParameter(gcf, &params, &numParams) != 1) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812f9ec);
                        status = s_08128744;
                    } else if (StarRec_PAL_strcmp(s_0812f65c, outputType) == 0) {
                        if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812f90c);
                        }
                        if (inst->gcf != 0 || inst->runningDomain != 0 || inst->running == 1) {
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812f93c);
                            }
                            if (inst->gcf != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812fa20);
                                status = s_08128744;
                            } else if (inst->runningDomain != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812fa5c);
                                status = s_08128744;
                            } else {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812faa4);
                                status = s_08129a10;
                            }
                            prompterFreePrompts(params, numParams);
                        } else {
                            inst->running = 1;
                            inst->gcf = resp;
                            inst->runningDomain = name;
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812f93c);
                            }
                            if (prompterStartPrompterThread(inst, concept, params, numParams) != 1) {
                                inst->gcf = 0;
                                inst->runningDomain = 0;
                                status = s_08128744;
                                prompterFreePrompts(params, numParams);
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812fac8);
                                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812f90c);
                                }
                                inst->running = 0;
                                if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812f93c);
                                }
                            }
                        }
                    } else if (StarRec_PAL_strcmp(s_0812f758, outputType) == 0) {
                        if (prompterDisplayText(inst, concept, params, numParams, &text) != 1) {
                            status = s_08128744;
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812fafc);
                        } else if (prompterSendPromptResp(resp, comp->cdispatcher, s_08128964, 0, text) != 1) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812fb28);
                            ret = 1;
                        }
                        resp = 0;
                        prompterFreePrompts(params, numParams);
                        if (text != 0) {
                            internStarRec_PAL_free(text);
                            text = 0;
                        }
                    } else {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812fb64);
                        status = s_08128744;
                        resp = 0;
                        prompterFreePrompts(params, numParams);
                    }
                }
            }
            if (status != 0) {
                if (prompterSendPromptResp(resp, comp->cdispatcher, status, 0, s_0812e3ec) != 1) {
                    GCFStruct_FreeGCFStruct(resp);
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812fb88);
                    ret = 1;
                }
                resp = 0;
            }
        }
    }
    return ret;
}
