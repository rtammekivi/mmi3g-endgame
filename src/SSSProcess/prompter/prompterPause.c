/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **inst,
                                const char **name) __asm__("FUN_080545d0");
int GCFStruct_CreateRespHeader(struct GCFStruct *gcf, struct GCFStruct **resp);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *key, const char **value);
int playerPauseAudioOut(struct PromptInst *inst, int pause) __asm__("FUN_08061e94");
int prompterSetErrorAndSendResp(void *cdispatcher, struct GCFStruct *gcf, const char *name,
                                const char *value) __asm__("FUN_0805b004");

extern char s_08128744[], s_08128964[], s_08129a10[], s_0812a450[], s_0812a4fc[], s_0812a508[], s_0812a600[],
    s_0812c95c[], s_0812c988[], s_0812c9ac[], s_0812c9d8[], s_0812ca0c[], s_0812ca30[], s_0812ca64[], s_0812ca94[],
    s_0812cac4[], s_0812caf4[], s_0812cb3c[], s_0812cb90[], s_0812cbe8[], s_0812cc2c[], s_0812cc60[], s_0812ccb8[],
    s_0812cd00[], s_0812cd2c[], s_0812cd84[], s_0812cdd0[], s_0812ce18[], s_0812ce24[], s_0812ce74[];

extern char s_0811e534[];

static inline int prompterSendPauseResp(void *cdispatcher, struct GCFStruct *gcf, const char *status)
{
    int ret = 1;

    if (cdispatcher == 0) {
        ret = 6;
    } else if (gcf == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812cd84);
        ret = 6;
    } else if (status == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812cdd0);
        ret = 6;
    } else if (prompterSetErrorAndSendResp(cdispatcher, gcf, s_0812ce18, status) != 1) {
        CDispatcher_SendError2Router(cdispatcher, s_0812ce24);
        ret = 9;
    }
    return ret;
}

int prompterPause(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805da84");

int prompterPause(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    struct GCFStruct *resp = 0;
    const char *name = 0;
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
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812c95c);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812c988);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812c9ac);
            ret = 1;
        } else {
            if (prompterGetPrompterInstance(comp, s_0811e534, &inst, &name) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812c9d8);
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812ca0c);
            } else if (GCFStruct_GetIdentifier(gcf, s_0812a450, &mode) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812ca30);
            } else {
                if (StarRec_PAL_strcmp(mode, s_0812a4fc) == 0) {
                    pause = 1;
                } else if (StarRec_PAL_strcmp(mode, s_0812a508) != 0) {
                    error = 1;
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812ca64);
                }
                if (error != 1) {
                    if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812ca94);
                    }
                    if (inst->running == 0) {
                        if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812cac4);
                        }
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812caf4);
                    } else if (inst->runningDomain == 0) {
                        if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812cac4);
                        }
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812a600);
                    } else if (StarRec_PAL_strcmp(inst->runningDomain, s_0811e534) != 0) {
                        if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812cac4);
                        }
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812cb3c);
                    } else if (inst->f292 == 1) {
                        if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812cac4);
                        }
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812cb90);
                    } else if (inst->paused == 0) {
                        if (pause == 0) {
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812cac4);
                            }
                            CDispatcher_SendInfo2Router(comp->cdispatcher, s_0812cbe8);
                            status = s_08128964;
                        } else if (inst->aborted == 0 && inst->f252 == 0 && inst->shutdownRunning == 0) {
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812cac4);
                            }
                            if (playerPauseAudioOut(inst, pause) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812cc2c);
                            } else {
                                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812ca94);
                                }
                                inst->paused = 1;
                                if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812cac4);
                                }
                                status = s_08128964;
                            }
                        } else {
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812cac4);
                            }
                            CDispatcher_SendInfo2Router(comp->cdispatcher, s_0812cc60);
                            status = s_08128964;
                        }
                    } else {
                        if (pause == 1) {
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812cac4);
                            }
                            CDispatcher_SendInfo2Router(comp->cdispatcher, s_0812ccb8);
                            status = s_08129a10;
                        } else if (inst->aborted == 0 && inst->f252 == 0 && inst->shutdownRunning == 0) {
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812cac4);
                            }
                            if (playerPauseAudioOut(inst, pause) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812cd00);
                            } else {
                                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812ca94);
                                }
                                inst->paused = 0;
                                if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812cac4);
                                }
                                status = s_08128964;
                            }
                        } else {
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_0812cac4);
                            }
                            CDispatcher_SendInfo2Router(comp->cdispatcher, s_0812cd2c);
                            status = s_08128964;
                            inst->paused = 0;
                        }
                    }
                }
            }
            if (prompterSendPauseResp(comp->cdispatcher, resp, status) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812ce74);
                GCFStruct_FreeGCFStruct(resp);
                ret = 1;
            }
            resp = 0;
        }
    }
    return ret;
}
