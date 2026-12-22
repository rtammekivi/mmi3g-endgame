/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterSendPrompterMessage(struct PromptInst *inst, int id) __asm__("FUN_08053e3c");
int playerPauseAudioOut(struct PromptInst *inst, int pause) __asm__("FUN_08061e94");
int StarRec_DecoderMgr_Abort(void *mgr, void *job) __asm__("FUN_0809e920");
int AmxSvcComp_RemoveInputChannel(void *amx, struct PromptChannel *channel) __asm__("FUN_0806fa08");
void prompterFreeStringTable(const char ***table) __asm__("FUN_080e611c");
void prompterFreeTextTable(struct PromptText **table) __asm__("FUN_080e6164");
void prompterFreeData(void **data) __asm__("FUN_080e61b0");

extern char s_08121338[], s_08121384[], s_081213c4[], s_081213f8[], s_08121424[], s_08121458[], s_08121490[],
    s_081214c4[], s_081214f8[], s_0812152c[], s_08121564[], s_081215a0[], s_081215e0[], s_08121620[], s_0812165c[],
    s_08121698[], s_081216cc[], s_08121708[], s_08121740[], s_08121778[], s_081217b0[], s_081217e8[], s_0812183c[],
    s_0812188c[], s_081218d8[], s_0812192c[], s_08121984[], s_081219d0[], s_08121a1c[], s_08121a6c[], s_08121ac0[],
    s_08121b10[], s_08121b60[], s_08121b98[];

static inline int prompterShutdown(struct PromptInst *inst)
{
    int ret = 1;
    int rc;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 6;
    } else if (inst->shutdownMutex == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08121338);
        ret = 6;
    } else if (inst->f100 == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08121384);
        ret = 6;
    } else {
        if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_081213c4);
        }
        if (inst->shutdownRunning == 1) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_081213f8);
        } else {
            if (inst->paused == 1) {
                if (playerPauseAudioOut(inst, 0) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08121424);
                }
                inst->paused = 0;
            }
            inst->shutdownRunning = 1;
            ret = prompterSendPrompterMessage(inst, 9);
            if (ret != 1) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_08121458);
            }
            if (StarRec_PAL_SemaSignal(inst->wait4ModeSwitch) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08121490);
            }
            if (inst->f252 == 0 && inst->aborted == 0 && inst->job != 0) {
                rc = StarRec_DecoderMgr_Abort(inst->f100, inst->job);
                if (rc != 0 && rc != 2) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_081214c4);
                    ret = 9;
                }
            }
        }
        inst->aborted = 0;
        inst->f252 = 0;
        if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_081214f8);
        }
    }
    return ret;
}

int prompterDeInitPromptInst(struct PromptInst **pinst) __asm__("FUN_08056500");

int prompterDeInitPromptInst(struct PromptInst **pinst)
{
    struct PromptInst *inst = 0;
    struct PromptMarker *marker = 0;
    struct PromptDomain *domain = 0;
    int empty = 0;
    int ret = 1;
    int st = 0;
    unsigned int count;
    void *result;
    unsigned int i;
    unsigned int j;
    int rc;

    if (pinst == 0) {
        ret = 6;
    } else if (*pinst == 0) {
        ret = 6;
    } else {
        inst = *pinst;
        if (inst->cdispatcher == 0) {
            ret = 6;
        } else {
        if (prompterShutdown(inst) != 1) {
            ret = 9;
            CDispatcher_SendError2Router(inst->cdispatcher, s_0812152c);
        }
        if (inst->thread != 0) {
            if (StarRec_PAL_ThreadWait(inst->thread, &result) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_08121564);
            }
            if (StarRec_PAL_ThreadDeInit(&inst->thread) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_081215a0);
            }
        }
        if (inst->otdLoaded == 1) {
            if (inst->f168 != 0)
                prompterFreeData(&inst->f168);
            if (inst->f172 != 0)
                prompterFreeData(&inst->f172);
            if (inst->prompts != 0)
                prompterFreeStringTable(&inst->prompts);
            if (inst->prompts144 != 0)
                prompterFreeStringTable(&inst->prompts144);
            if (inst->prompts148 != 0)
                prompterFreeStringTable(&inst->prompts148);
            if (inst->prompts152 != 0)
                prompterFreeStringTable(&inst->prompts152);
            if (inst->texts128 != 0)
                prompterFreeTextTable(&inst->texts128);
            if (inst->texts132 != 0)
                prompterFreeTextTable(&inst->texts132);
            if (inst->texts != 0)
                prompterFreeTextTable(&inst->texts);
        }
        inst->otdLoaded = 0;
        if (inst->f156 != 0)
            dynstring_deInit(&inst->f156);
        if (inst->f160 != 0)
            dynstring_deInit(&inst->f160);
        if (inst->subdir != 0)
            dynstring_deInit(&inst->subdir);
        if (inst->domains != 0) {
            count = 0;
            if (StarRec_DynArray_GetSize(inst->domains, &count) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_081215e0);
            } else {
                for (i = 0; i < count; i++) {
                    if (StarRec_DynArray_Get(inst->domains, i, &domain) != 0) {
                        ret = 9;
                        CDispatcher_SendError2Router(inst->cdispatcher, s_08121620);
                    } else if (domain != 0) {
                        if (domain->name != 0) {
                            internStarRec_PAL_free(domain->name);
                            domain->name = 0;
                        }
                        if (domain->mode != 0) {
                            internStarRec_PAL_free(domain->mode);
                            domain->mode = 0;
                        }
                        if (domain->handles != 0) {
                            for (j = 0; j < domain->count; j++) {
                                if (domain->handles[j].f4 != 0) {
                                    internStarRec_PAL_free(domain->handles[j].f4);
                                    domain->handles[j].f4 = 0;
                                }
                            }
                            internStarRec_PAL_free(domain->handles);
                            domain->handles = 0;
                        }
                        internStarRec_PAL_free(domain);
                        domain = 0;
                    }
                }
            }
            if (StarRec_DynArray_DeInit(&inst->domains) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_0812165c);
            }
        }
        if (inst->queue != 0) {
            if (MsgQueue_DeInit(&inst->queue) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_08121698);
            }
            inst->queue = 0;
        }
        if (inst->f92 != 0) {
            if (GCFStruct_FreeGCFStruct(inst->f92) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_081216cc);
            }
            inst->f92 = 0;
        }
        if (inst->markers != 0) {
            if (StarRec_LL_isEmpty(inst->markers, &empty) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_08121708);
            }
            if (empty == 0) {
                if (StarRec_LL_getFirst(inst->markers, &marker) != 0) {
                    ret = 9;
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08121740);
                } else {
                    while (marker != 0) {
                        if (marker->gcf != 0) {
                            GCFStruct_FreeGCFStruct(marker->gcf);
                            marker->gcf = 0;
                        }
                        internStarRec_PAL_free(marker);
                        marker = 0;
                        rc = StarRec_LL_getNext(inst->markers, &marker);
                        if (rc != 0 && rc != 3) {
                            ret = 9;
                            CDispatcher_SendError2Router(inst->cdispatcher, s_08121778);
                            marker = 0;
                        }
                    }
                }
            }
            if (inst->markers != 0) {
                st = StarRec_LL_deInit(&inst->markers);
                if (st != 0) {
                    ret = 9;
                    CDispatcher_SendError2Router(inst->cdispatcher, s_081217b0);
                }
            }
        }
        if (inst->markerDelayMutex != 0) {
            if (StarRec_PAL_MutexDeInit(&inst->markerDelayMutex) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_081217e8);
            }
        }
        if (inst->runningMutex != 0) {
            if (StarRec_PAL_MutexDeInit(&inst->runningMutex) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_0812183c);
            }
        }
        if (inst->userlevelMutex != 0) {
            if (StarRec_PAL_MutexDeInit(&inst->userlevelMutex) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_0812188c);
            }
        }
        if (inst->shutdownMutex != 0) {
            if (StarRec_PAL_MutexDeInit(&inst->shutdownMutex) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_081218d8);
            }
        }
        if (inst->amxModeMutex != 0) {
            if (StarRec_PAL_MutexDeInit(&inst->amxModeMutex) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_0812192c);
            }
        }
        if (inst->aoWindowSema != 0) {
            if (StarRec_PAL_SemaDeInit(&inst->aoWindowSema) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_08121984);
            }
        }
        if (inst->rsetSema != 0) {
            if (StarRec_PAL_SemaDeInit(&inst->rsetSema) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_081219d0);
            }
        }
        if (inst->fragmentSema != 0) {
            if (StarRec_PAL_SemaDeInit(&inst->fragmentSema) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_08121a1c);
            }
        }
        if (inst->wait4ModeSwitch != 0) {
            if (StarRec_PAL_SemaDeInit(&inst->wait4ModeSwitch) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_08121a6c);
            }
        }
        if (inst->gcf != 0) {
            if (GCFStruct_FreeGCFStruct(inst->gcf) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_081216cc);
            }
            inst->gcf = 0;
        }
        if (inst->waitRespGcf != 0) {
            if (GCFStruct_FreeGCFStruct(inst->waitRespGcf) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_08121ac0);
            }
            inst->waitRespGcf = 0;
        }
        if (inst->abortRespGcf != 0) {
            if (GCFStruct_FreeGCFStruct(inst->abortRespGcf) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_08121b10);
            }
            inst->abortRespGcf = 0;
        }
        inst->shutdownRunning = 0;
        if (inst->channel != 0 && inst->f72 != 0) {
            if (inst->modeSwitchCbSet == 1) {
                if (inst->channel->setModeSwitchCb(inst->channel, 0, 0, 0, 1) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08121b60);
                }
            }
            if (AmxSvcComp_RemoveInputChannel(inst->f72, inst->channel) != 0) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_08121b98);
            }
        }
        if (inst->name != 0) {
            internStarRec_PAL_free((void *)inst->name);
            inst->name = 0;
        }
        }
        internStarRec_PAL_free(*pinst);
        *pinst = 0;
    }
    return ret;
}
