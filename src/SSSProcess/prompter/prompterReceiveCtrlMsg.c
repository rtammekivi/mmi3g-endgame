/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterSendPrompterMessage(struct PromptInst *inst, int id) __asm__("FUN_08053e3c");
int playerPauseAudioOut(struct PromptInst *inst, int pause) __asm__("FUN_08061e94");
int StarRec_DecoderMgr_Abort(void *mgr, void *job) __asm__("FUN_0809e920");
int prompterExtractOTDFileNamePath(struct PromptInst *inst, const char *value, dynstring_t **name,
                                   dynstring_t **path) __asm__("FUN_0805433c");
int prompterLoadOTD(struct PromptInst *inst, const unsigned char *fileName,
                    const char *filePath) __asm__("FUN_08057904");
int CDispatcher_GetSvcConfig(void *d, const char *svc, const char *key, struct GCFFv **fv);
int StarRec_LL_seek(void *l, void *item);
int StarRec_PAL_SemaWait(void *s);
extern void *s_0817f5d4;
int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **inst,
                                struct PromptDomain **elem) __asm__("FUN_080545d0");

extern char s_0811e534[], s_08122be0[], s_08122c34[], s_08122c90[], s_08122cc4[], s_08122cf8[], s_08122d3c[],
    s_08122d94[], s_08122dc8[], s_08122e00[], s_08122e38[], s_08122e70[], s_08122eb8[], s_08122ef8[], s_08122f28[],
    s_08122f70[], s_08122fa0[], s_08122fd8[], s_08123024[], s_08123054[], s_08123088[], s_081230bc[], s_081230ec[],
    s_0812311c[], s_08123154[], s_0812318c[], s_081231c0[], s_081231f8[], s_08123238[], s_08123264[], s_08123298[],
    s_081232a0[], s_081232dc[], s_08123330[], s_08123370[], s_081233ac[], s_081233e8[], s_08123424[], s_08123460[],
    s_0812349c[], s_081234d8[], s_08123514[], s_08123548[], s_0811f08c[];

static inline int prompterReset(struct PromptInst *inst)
{
    int ret = 1;
    int rc = 0;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 6;
    } else if (inst->shutdownMutex == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08122e70);
        ret = 6;
    } else if (inst->f100 == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08122eb8);
        ret = 6;
    } else {
        if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08122ef8);
        }
        if (inst->shutdownRunning == 1) {
            inst->f252 = 0;
        } else {
            inst->f252 = 1;
            if (StarRec_PAL_MutexWait(inst->amxModeMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08122f28);
            }
            if (inst->setWaiting == 1) {
                if (StarRec_PAL_SemaSignal(inst->wait4ModeSwitch) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08122f70);
                } else
                    inst->setWaiting = 0;
            } else if (inst->resetWaiting == 1) {
                if (StarRec_PAL_SemaSignal(inst->wait4ModeSwitch) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08122fa0);
                } else
                    inst->resetWaiting = 0;
            }
            inst->setPending = 0;
            inst->resetPending = 0;
            if (StarRec_PAL_MutexSignal(inst->amxModeMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08122fd8);
            }
            if (inst->paused == 1) {
                if (playerPauseAudioOut(inst, 0) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08123024);
                }
                inst->paused = 0;
            }
            ret = prompterSendPrompterMessage(inst, 8);
            if (ret != 1) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_08123054);
            }
            if (inst->aborted == 0 && inst->job != 0) {
                rc = StarRec_DecoderMgr_Abort(inst->f100, inst->job);
                if (rc != 0 && rc != 2) {
                    ret = 9;
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08123088);
                }
            }
        }
        inst->aborted = 0;
        if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_081230bc);
        }
    }
    return ret;
}

static inline int prompterResetPrompting(struct PromptComp *comp)
{
    struct PromptInst *inst = 0;
    int ret = 1;
    int empty = 0;
    int rc;

    if (comp->instances == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08122d3c);
        ret = 6;
    } else if (StarRec_LL_isEmpty(comp->instances, &empty) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08122d94);
        ret = 9;
    } else if (empty == 0) {
        if (StarRec_LL_getFirst(comp->instances, &inst) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08122dc8);
            ret = 9;
        } else {
            while (inst != 0) {
                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08122e00);
                }
                if (inst->running == 1 && inst->f252 == 0 && inst->shutdownRunning == 0) {
                    if (inst->rsetSema == 0) {
                        if (StarRec_PAL_SemaInit(&inst->rsetSema, 0) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_08122e38);
                            ret = 9;
                        }
                    }
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08122e00);
                    }
                    if (prompterReset(inst) != 1) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_081230ec);
                        ret = 9;
                    } else if (inst->rsetSema != 0) {
                        if (StarRec_PAL_SemaWait(inst->rsetSema) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812311c);
                            ret = 9;
                        }
                    }
                    if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08122e00);
                    }
                    if (inst->rsetSema != 0) {
                        if (StarRec_PAL_SemaDeInit(&inst->rsetSema) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_08123154);
                            ret = 9;
                        }
                    }
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08122e00);
                        ret = 9;
                    }
                } else {
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08122e00);
                    }
                }
                inst = 0;
                rc = StarRec_LL_getNext(comp->instances, &inst);
                if (rc != 0 && rc != 3) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812318c);
                    ret = 9;
                    inst = 0;
                }
            }
        }
    }
    return ret;
}

int prompterReceiveCtrlMsg(void *arg, struct GCFStruct *gcf) __asm__("FUN_08057d80");

int prompterReceiveCtrlMsg(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    struct GCFFv *fv = 0;
    dynstring_t *name = 0;
    dynstring_t *path = 0;
    struct PromptDomain *elem = 0;
    int empty = 0;
    int found = 0;
    int load = 0;
    int ret = 0;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (comp->params == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08122be0);
            ret = 1;
        } else if (comp->params->svcName == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08122c34);
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08122c90);
            ret = 1;
        } else if (gcf->type != 5) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08122cc4);
            ret = 1;
        } else {
            switch (gcf->f4) {
            case 12:
                if (prompterResetPrompting(comp) != 1) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_081231c0);
                    ret = 1;
                }
                break;
            case 8:
                if (prompterGetPrompterInstance(comp, s_0811e534, &inst, &elem) != 1) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_081231f8);
                    ret = 1;
                } else if (inst == 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08123238);
                    ret = 1;
                } else {
                    if (StarRec_LL_isEmpty(comp->systemcalls, &empty) != 0) {
                        empty = 1;
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08123264);
                    }
                    if (empty != 1) {
                        if (StarRec_LL_seek(comp->systemcalls, s_0817f5d4) == 0)
                            found = 1;
                    }
                    found |= empty == 1;
                    if (found) {
                        if (CDispatcher_GetSvcConfig(comp->cdispatcher, comp->params->svcName, s_08123298, &fv) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_081232a0);
                            ret = 1;
                        } else if (fv == 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_081232dc);
                            ret = 1;
                        } else if (StarRec_PAL_strcmp(fv->value, s_0811f08c) != 0) {
                            if (prompterExtractOTDFileNamePath(inst, fv->value, &name, &path) != 1) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_08123330);
                                ret = 1;
                            } else {
                                if (name != 0 || path != 0) {
                                    if (path != 0) {
                                        if (inst->f160 == 0) {
                                            if (dynstring_init(&inst->f160) != 0) {
                                                CDispatcher_SendError2Router(comp->cdispatcher, s_08123370);
                                                ret = 1;
                                            } else {
                                                if (dynstring_append(inst->f160, path->str) != 0) {
                                                    CDispatcher_SendError2Router(comp->cdispatcher, s_081233ac);
                                                    ret = 1;
                                                }
                                                load = 1;
                                            }
                                        } else if (StarRec_PAL_strcmp(path->str, inst->f160->str) != 0) {
                                            if (dynstring_reset(inst->f160) != 0) {
                                                CDispatcher_SendError2Router(comp->cdispatcher, s_081233e8);
                                                ret = 1;
                                            } else {
                                                if (dynstring_append(inst->f160, path->str) != 0) {
                                                    CDispatcher_SendError2Router(comp->cdispatcher, s_08123424);
                                                    ret = 1;
                                                }
                                                load = 1;
                                            }
                                        }
                                    }
                                    if (ret == 0) {
                                        if (name != 0) {
                                            if (inst->f160 != 0) {
                                                if (inst->f156 == 0) {
                                                    if (dynstring_init(&inst->f156) != 0) {
                                                        CDispatcher_SendError2Router(comp->cdispatcher, s_08123460);
                                                        ret = 1;
                                                    } else {
                                                        if (dynstring_append(inst->f156, name->str) != 0) {
                                                            CDispatcher_SendError2Router(comp->cdispatcher, s_081234d8);
                                                            ret = 1;
                                                        }
                                                        load = 1;
                                                    }
                                                } else if (StarRec_PAL_strcmp(name->str, inst->f156->str) != 0) {
                                                    if (dynstring_reset(inst->f156) != 0) {
                                                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812349c);
                                                        ret = 1;
                                                    } else {
                                                        if (dynstring_append(inst->f156, name->str) != 0) {
                                                            CDispatcher_SendError2Router(comp->cdispatcher, s_081234d8);
                                                            ret = 1;
                                                        }
                                                        load = 1;
                                                    }
                                                }
                                            } else {
                                                CDispatcher_SendError2Router(comp->cdispatcher, s_08123514);
                                                ret = 1;
                                            }
                                        } else if (inst->f156 != 0) {
                                            dynstring_deInit(&inst->f156);
                                        }
                                    }
                                }
                                if (ret == 0 && load) {
                                    if (inst->f156 != 0 && inst->f160 != 0) {
                                        if (prompterLoadOTD(inst, (const unsigned char *)inst->f156->str,
                                                            inst->f160->str) != 1) {
                                            CDispatcher_SendError2Router(comp->cdispatcher, s_08123548);
                                        }
                                    }
                                }
                            }
                        }
                        if (name != 0)
                            dynstring_deInit(&name);
                        if (path != 0)
                            dynstring_deInit(&path);
                        if (ret != 0) {
                            if (inst->f156 != 0)
                                dynstring_deInit(&inst->f156);
                            if (inst->f160 != 0)
                                dynstring_deInit(&inst->f160);
                        }
                    }
                }
                break;
            default:
                CDispatcher_SendError2Router(comp->cdispatcher, s_08122cf8);
                ret = 1;
                break;
            }
        }
    }
    return ret;
}
