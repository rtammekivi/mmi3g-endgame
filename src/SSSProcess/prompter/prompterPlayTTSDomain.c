/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **inst,
                                const char **name) __asm__("FUN_080545d0");
int GCFStruct_CreateRespHeader(struct GCFStruct *gcf, struct GCFStruct **resp);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *key, const char **value);
int GCFStruct_GetInteger(struct GCFStruct *gcf, const char *key, int **value);
int prompterSetErrorAndSendResp(void *cdispatcher, struct GCFStruct *gcf, const char *name,
                                const char *value) __asm__("FUN_0805b004");
int prompterPlay_StartPrompterThread(struct PromptInst *inst, unsigned int id, const void *data, unsigned int len,
                                     struct GCFStruct *gcf) __asm__("FUN_08056e98");

extern char s_08128744[], s_081287bc[], s_08128964[], s_08129904[], s_08129a10[], s_0812c4a0[], s_0812c4d4[],
    s_0812c500[], s_0812c534[], s_0812c570[], s_0812c5a0[], s_0812c5e0[], s_0812c614[], s_0812c650[], s_0812c680[],
    s_0812c6b0[], s_0812c6e0[], s_0812c714[], s_0812c74c[], s_0812c784[], s_0812c7c8[], s_0812c7fc[], s_0812c858[],
    s_0812c8b0[], s_0812c8c4[], s_0812c924[];

extern cha;

static inline int prompterSendPlayTTSDomainResp(void *cdispatcher, struct GCFStruct *gcf, const char *status)
{
    int ret = 1;

    if (cdispatcher == 0) {
        ret = 6;
    } else if (gcf == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812c7fc);
        ret = 6;
    } else if (status == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812c858);
        ret = 6;
    } else if (prompterSetErrorAndSendResp(cdispatcher, gcf, s_0812c8b0, status) != 1) {
        CDispatcher_SendError2Router(cdispatcher, s_0812c8c4);
        ret = 9;
    }
    return ret;
}

int prompterPlayTTSDomain(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805d7a0");

int prompterPlayTTSDomain(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    struct GCFStruct *resp = 0;
    const char *status = s_08128744;
    const char *name = 0;
    const char *domain = 0;
    const char *text = 0;
    dynstring_t *ds = 0;
    int ret = 0;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812c4a0);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812c4d4);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812c500);
            ret = 1;
        } else {
            if (GCFStruct_GetString(gcf, s_081287bc, &domain) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812c534);
            } else if (StarRec_PAL_strlen(domain) == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812c570);
            } else if (GCFStruct_GetString(gcf, s_08129904, &text) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812c5a0);
            } else if (StarRec_PAL_strlen(text) == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812c5e0);
            } else if (prompterGetPrompterInstance(comp, domain, &inst, &name) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812c614);
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812c650);
            } else if (dynstring_init(&ds) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812c680);
            } else if (dynstring_append(ds, s_0812c6b0, domain, text) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812c6e0);
            } else {
                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812c714);
                }
                if (inst->running == 1) {
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812c74c);
                    }
                    status = s_08129a10;
                } else {
                    inst->running = 1;
                    inst->runningDomain = name;
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812c74c);
                    }
                    if (prompterPlay_StartPrompterThread(inst, 3, ds->str, ds->len + 1, 0) != 1) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812c784);
                        if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812c714);
                        }
                        inst->running = 0;
                        inst->runningDomain = 0;
                        if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812c74c);
                        }
                    } else {
                        status = s_08128964;
                    }
                }
            }
            if (ds != 0) {
                if (dynstring_deInit(&ds) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812c7c8);
                }
            }
            if (prompterSendPlayTTSDomainResp(comp->cdispatcher, resp, status) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812c924);
                GCFStruct_FreeGCFStruct(resp);
                ret = 1;
            }
        }
    }
    return ret;
}
