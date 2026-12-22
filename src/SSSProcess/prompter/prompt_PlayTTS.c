/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **inst,
                                const char **name) __asm__("FUN_080545d0");
int GCFStruct_CreateRespHeader(struct GCFStruct *gcf, struct GCFStruct **resp);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *key, const char **value);
int prompterPlay_StartPrompterThread(struct PromptInst *inst, unsigned int id, const char *data, unsigned int len,
                                     struct GCFStruct *gcf) __asm__("FUN_08056e98");
int prompterSendPlayTTSResp(struct GCFStruct *gcf, void *cdispatcher, const char *status) __asm__("FUN_0805ba78");

int prompt_PlayTTS(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805bae4");

extern char s_08128744[], s_081297c0[], s_081297ec[], s_08129814[], s_08129844[], s_0812987c[], s_081298a0[],
    s_081298d0[], s_08129904[], s_08129910[], s_08129938[], s_08129968[], s_081299a4[], s_081299ec[], s_08129a10[],
    s_08129a24[], s_08129a60[];

extern char s_0811e534[];

int prompt_PlayTTS(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    struct GCFStruct *resp = 0;
    const char *domain = 0;
    const char *text = 0;
    const char *status = 0;
    int ret = 0;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_081297c0);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_081297ec);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08129814);
            ret = 1;
        } else {
            if (prompterGetPrompterInstance(comp, s_0811e534, &inst, &domain) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08129844);
                status = s_08128744;
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812987c);
                status = s_08128744;
            } else {
                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_081298a0);
                }
                if (inst->running == 1) {
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_081298d0);
                    }
                    status = s_08129a10;
                } else {
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_081298d0);
                    }
                    if (GCFStruct_GetString(gcf, s_08129904, &text) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08129910);
                        status = s_08128744;
                    } else if (StarRec_PAL_strlen(text) == 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08129938);
                        status = s_08128744;
                    } else {
                        if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_081298a0);
                        }
                        if (inst->gcf != 0 || inst->runningDomain != 0 || inst->running == 1) {
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_081298d0);
                            }
                            if (inst->gcf != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_08129968);
                                status = s_08128744;
                            } else if (inst->runningDomain != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_081299a4);
                                status = s_08128744;
                            } else {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_081299ec);
                                status = s_08129a10;
                            }
                        } else {
                            inst->running = 1;
                            inst->gcf = resp;
                            inst->runningDomain = domain;
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_081298d0);
                            }
                            if (prompterPlay_StartPrompterThread(inst, 3, text, StarRec_PAL_strlen(text) + 1, 0) != 1) {
                                inst->gcf = 0;
                                inst->runningDomain = 0;
                                CDispatcher_SendError2Router(comp->cdispatcher, s_08129a24);
                                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_081298a0);
                                }
                                inst->running = 0;
                                if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_081298d0);
                                }
                                status = s_08128744;
                            }
                        }
                    }
                }
            }
            if (status != 0) {
                if (prompterSendPlayTTSResp(resp, comp->cdispatcher, status) != 1) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08129a60);
                    GCFStruct_FreeGCFStruct(resp);
                    ret = 1;
                }
            }
            resp = 0;
        }
    }
    return ret;
}
