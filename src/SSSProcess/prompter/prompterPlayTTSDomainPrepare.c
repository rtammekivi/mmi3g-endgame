/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **inst,
                                const char **name) __asm__("FUN_080545d0");
int GCFStruct_CreateRespHeader(struct GCFStruct *gcf, struct GCFStruct **resp);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *key, const char **value);
int GCFStruct_AppendIntFV(struct GCFStruct *gcf, const char *key, int value);
int prompterSetErrorAndSendResp(void *cdispatcher, struct GCFStruct *gcf, const char *name,
                                const char *value) __asm__("FUN_0805b004");
struct PromptDomain *prompterGetPreProcDataDomainArrayElem(struct PromptInst *inst,
                                                           const char *domain) __asm__("FUN_080547d4");
int prompterPlay_StartPrompterThread(struct PromptInst *inst, unsigned int id, const char *data, unsigned int len,
                                     struct PromptHandle *handle) __asm__("FUN_08056e98");

extern char s_08128744[], s_081287bc[], s_08128964[], s_08129904[], s_08129a10[], s_0812aaf4[], s_0812aedc[],
    s_0812c6b0[], s_0812fbb8[], s_0812fbf4[], s_0812fc28[], s_0812fc6c[], s_0812fca4[], s_0812fcec[], s_0812fd28[],
    s_0812fd60[], s_0812fda4[], s_0812fddc[], s_0812fe1c[], s_0812fe60[], s_0812feac[], s_0812fee4[], s_0812ff30[],
    s_0812ff70[], s_0812ffa8[], s_08130010[], s_08130078[], s_081300ec[], s_08130108[];

static inline int prompterSendPlayTTSDomainPrepareResp(struct GCFStruct *gcf, void *cdispatcher, int handle,
                                                       const char *status)
{
    int ret = 1;

    if (cdispatcher == 0) {
        ret = 6;
    } else if (gcf == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812ffa8);
        ret = 6;
    } else if (status == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_08130010);
        ret = 6;
    } else if (GCFStruct_AppendIntFV(gcf, s_0812aaf4, handle) != 0) {
        CDispatcher_SendError2Router(cdispatcher, s_08130078);
        ret = 9;
    } else if (prompterSetErrorAndSendResp(cdispatcher, gcf, s_081300ec, status) != 1) {
        CDispatcher_SendError2Router(cdispatcher, s_08130108);
        ret = 9;
    }
    return ret;
}

int prompterPlayTTSDomainPrepare(void *arg, struct GCFStruct *gcf) __asm__("FUN_080601b0");

int prompterPlayTTSDomainPrepare(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    struct GCFStruct *resp = 0;
    const char *status = s_08128744;
    const char *name = 0;
    const char *domain = 0;
    const char *text = 0;
    dynstring_t *ds = 0;
    int handle = -1;
    int found = 0;
    int ret = 0;
    struct PromptDomain *elem;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812fbb8);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812fbf4);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812fbf4);
            ret = 1;
        } else {
            if (GCFStruct_GetString(gcf, s_081287bc, &domain) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812fc28);
            } else if (StarRec_PAL_strlen(domain) == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812fc6c);
            } else if (GCFStruct_GetString(gcf, s_08129904, &text) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812fca4);
            } else if (StarRec_PAL_strlen(text) == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812fcec);
            } else if (dynstring_init(&ds) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812fd28);
            } else if (prompterGetPrompterInstance(comp, domain, &inst, &name) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812fd60);
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812fda4);
            } else {
                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812fddc);
                }
                if (inst->running == 1) {
                    status = s_08129a10;
                } else {
                    elem = prompterGetPreProcDataDomainArrayElem(inst, domain);
                    if (elem == 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0812fe1c);
                    } else {
                        handle = 0;
                        while (handle < elem->count && !found) {
                            if (elem->handles[handle].f0 == PROMPT_DATA_EMPTY) {
                                found = 1;
                                elem->handles[handle].f0 = PROMPT_DATA_RESERVED;
                            } else {
                                handle++;
                            }
                        }
                        if (!found) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0812fe60);
                            handle = -1;
                        } else {
                            inst->running = 1;
                            inst->f292 = 1;
                            inst->runningDomain = name;
                            if (dynstring_append(ds, s_0812c6b0, domain, text) != 0) {
                                CDispatcher_SendError2Router(inst->cdispatcher, s_0812feac);
                                elem->handles[handle].f0 = PROMPT_DATA_EMPTY;
                                inst->running = 0;
                                inst->f292 = 0;
                                inst->runningDomain = 0;
                                handle = -1;
                            } else if (prompterPlay_StartPrompterThread(inst, 5, ds->str, ds->len + 1,
                                                                        &elem->handles[handle]) != 1) {
                                CDispatcher_SendError2Router(inst->cdispatcher, s_0812fee4);
                                elem->handles[handle].f0 = PROMPT_DATA_EMPTY;
                                handle = -1;
                                inst->running = 0;
                                inst->f292 = 0;
                                inst->runningDomain = 0;
                            } else {
                                status = s_08128964;
                            }
                        }
                    }
                }
                if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812ff30);
                }
            }
            if (ds != 0) {
                if (dynstring_deInit(&ds) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812ff70);
                }
            }
            if (prompterSendPlayTTSDomainPrepareResp(resp, comp->cdispatcher, handle, status) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812aedc);
                GCFStruct_FreeGCFStruct(resp);
                ret = 1;
            }
        }
    }
    return ret;
}
