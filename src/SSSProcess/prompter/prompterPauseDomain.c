/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **inst,
                                const char **name) __asm__("FUN_080545d0");
int GCFStruct_CreateRespHeader(struct GCFStruct *gcf, struct GCFStruct **resp);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *key, const char **value);
int playerPauseAudioOut(struct PromptInst *inst, int pause) __asm__("FUN_08061e94");
int prompterSetErrorAndSendResp(void *cdispatcher, struct GCFStruct *gcf, const char *name,
                                const char *value) __asm__("FUN_0805b004");

extern char s_08128744[], s_081287bc[], s_08128964[], s_08129a10[], s_0812a350[], s_0812a384[], s_0812a3b0[],
    s_0812a3e4[], s_0812a420[], s_0812a450[], s_0812a45c[], s_0812a494[], s_0812a4d0[], s_0812a4fc[], s_0812a508[],
    s_0812a514[], s_0812a548[], s_0812a57c[], s_0812a5b4[], s_0812a600[], s_0812a648[], s_0812a6a8[], s_0812a708[],
    s_0812a754[], s_0812a78c[], s_0812a7ec[], s_0812a838[], s_0812a86c[], s_0812a8c8[], s_0812a920[], s_0812a974[],
    s_0812a988[], s_0812a9e4[];

static inline int prompterSendPauseDomainResp(void *cdispatcher, struct GCFStruct *gcf, const char *status)
{
    int ret = 1;

    if (cdispatcher == 0) {
        ret = 6;
    } else if (gcf == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812a8c8);
        ret = 6;
    } else if (status == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812a920);
        ret = 6;
    } else if (prompterSetErrorAndSendResp(cdispatcher, gcf, s_0812a974, status) != 1) {
        CDispatcher_SendError2Router(cdispatcher, s_0812a988);
        ret = 9;
    }
    return ret;
}

int prompterPauseDomain(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805c448");

int prompterPauseDomain(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    struct GCFStruct *resp = 0;
    const char *name = 0;
    const char *domain = 0;
    const char *mode = 0;
    int pause = 0;
    int error = 0;
    int ret = 0;
    const char *status = s_08128744;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812a350);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812a384);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812a3b0);
            ret = 1;
        } else {
            if (GCFStruct_GetString(gcf, s_081287bc, &domain) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a3e4);
            } else if (StarRec_PAL_strlen(domain) == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a420);
            } else if (GCFStruct_GetIdentifier(gcf, s_0812a450, &mode) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a45c);
            } else if (prompterGetPrompterInstance(comp, domain, &inst, &name) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a494);
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a4d0);
            } else {
                if (StarRec_PAL_strcmp(mode, s_0812a4fc) == 0) {
                    pause = 1;
                } else if (StarRec_PAL_strcmp(mode, s_0812a508) != 0) {
                    error = 1;
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812a514);
                }
                if (error != 1) {
                    if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812a548);
                    }
                    if (inst->running == 0) {
                        if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812a57c);
                        }
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812a5b4);
                    } else if (inst->runningDomain == 0) {
                        if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812a57c);
                        }
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812a600);
                    } else if (StarRec_PAL_strcmp(inst->runningDomain, domain) != 0) {
                        if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812a57c);
                        }
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812a648);
                    } else if (inst->f292 == 1) {
                        if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812a57c);
                        }
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812a6a8);
                    } else if (inst->paused == 0) {
                        if (pause == 0) {
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a57c);
                            }
                            CDispatcher_SendInfo2Router(comp->cdispatcher, s_0812a708);
                            status = s_08128964;
                        } else if (inst->aborted == 0 && inst->f252 == 0 && inst->shutdownRunning == 0) {
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a57c);
                            }
                            if (playerPauseAudioOut(inst, pause) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a754);
                            } else {
                                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812a548);
                                }
                                inst->paused = 1;
                                if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812a57c);
                                }
                                status = s_08128964;
                            }
                        } else {
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a57c);
                            }
                            CDispatcher_SendInfo2Router(comp->cdispatcher, s_0812a78c);
                            status = s_08128964;
                        }
                    } else {
                        if (pause == 1) {
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a57c);
                            }
                            CDispatcher_SendInfo2Router(comp->cdispatcher, s_0812a7ec);
                            status = s_08129a10;
                        } else if (inst->aborted == 0 && inst->f252 == 0 && inst->shutdownRunning == 0) {
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a57c);
                            }
                            if (playerPauseAudioOut(inst, pause) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a838);
                            } else {
                                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812a548);
                                }
                                inst->paused = 0;
                                if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812a57c);
                                }
                                status = s_08128964;
                            }
                        } else {
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a57c);
                            }
                            CDispatcher_SendInfo2Router(comp->cdispatcher, s_0812a86c);
                            status = s_08128964;
                            inst->paused = 0;
                        }
                    }
                }
            }
            if (prompterSendPauseDomainResp(comp->cdispatcher, resp, status) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812a9e4);
                GCFStruct_FreeGCFStruct(resp);
                ret = 1;
            }
            resp = 0;
        }
    }
    return ret;
}
