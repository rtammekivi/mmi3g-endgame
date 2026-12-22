/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **inst,
                                const char **name) __asm__("FUN_080545d0");
int GCFStruct_CreateRespHeader(struct GCFStruct *gcf, struct GCFStruct **resp);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *key, const char **value);
int GCFStruct_GetInteger(struct GCFStruct *gcf, const char *key, int **value);
int prompterSetErrorAndSendResp(void *cdispatcher, struct GCFStruct *gcf, const char *name,
                                const char *value) __asm__("FUN_0805b004");
struct PromptDomain *prompterGetPreProcDataDomainArrayElem(struct PromptInst *inst,
                                                           const char *domain) __asm__("FUN_080547d4");

extern char s_08128744[], s_081287bc[], s_08128964[], s_08129a10[], s_0812aa1c[], s_0812aa54[], s_0812aa84[],
    s_0812aac0[], s_0812aaf4[], s_0812aafc[], s_0812ab3c[], s_0812ab80[], s_0812abc0[], s_0812abf0[], s_0812ac28[],
    s_0812ac64[], s_0812aca8[], s_0812ace8[], s_0812ad38[], s_0812ad70[], s_0812adac[], s_0812ae08[], s_0812ae64[],
    s_0812ae7c[], s_0812aedc[];

extern cha;

static inline int prompterSendTTSDomainFlushResp(void *cdispatcher, struct GCFStruct *gcf, const char *status)
{
    int ret = 1;

    if (cdispatcher == 0) {
        ret = 6;
    } else if (gcf == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812adac);
        ret = 6;
    } else if (status == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812ae08);
        ret = 6;
    } else if (prompterSetErrorAndSendResp(cdispatcher, gcf, s_0812ae64, status) != 1) {
        CDispatcher_SendError2Router(cdispatcher, s_0812ae7c);
        ret = 9;
    }
    return ret;
}

int prompterTTSDomainFlush(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805c89c");

int prompterTTSDomainFlush(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    struct GCFStruct *resp = 0;
    const char *name = 0;
    const char *domain = 0;
    int *handle = 0;
    int mismatch = 0;
    const char *status = s_08128744;
    int ret = 0;
    struct PromptDomain *elem;
    unsigned int i;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812aa1c);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812aa54);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812aa54);
            ret = 1;
        } else {
            if (GCFStruct_GetString(gcf, s_081287bc, &domain) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812aa84);
            } else if (StarRec_PAL_strlen(domain) == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812aac0);
            } else if (GCFStruct_GetInteger(gcf, s_0812aaf4, &handle) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812aafc);
            } else if (*handle < -1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812ab3c);
            } else if (prompterGetPrompterInstance(comp, domain, &inst, &name) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812ab80);
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812abc0);
            } else {
                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812abf0);
                }
                if (inst->runningDomain == 0 || StarRec_PAL_strcmp(inst->runningDomain, domain) != 0)
                    mismatch = 1;
                if (inst->running == 1 && mismatch == 0) {
                    status = s_08129a10;
                } else {
                    elem = prompterGetPreProcDataDomainArrayElem(inst, domain);
                    if (elem == 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0812ac28);
                    } else if (elem->count != 0) {
                        if (*handle == -1) {
                        status = s_08128964;
                        for (i = 0; i < elem->count; i++) {
                            if (elem->handles[i].f0 != 2) {
                                if (elem->handles[i].f4 == 0) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812ac64);
                                    status = s_08128744;
                                } else {
                                    elem->handles[i].f0 = 0;
                                    internStarRec_PAL_free(elem->handles[i].f4);
                                    elem->handles[i].f4 = 0;
                                    elem->handles[i].f8 = 0;
                                }
                            }
                        }
                    } else if (elem->count <= *handle) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812aca8);
                    } else if (elem->handles[*handle].f0 != 2) {
                        CDispatcher_SendInfo2Router(comp->cdispatcher, s_0812ace8);
                        status = s_08128964;
                    } else if (elem->handles[*handle].f4 == 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812ac64);
                    } else {
                        elem->handles[*handle].f0 = 0;
                        internStarRec_PAL_free(elem->handles[*handle].f4);
                        elem->handles[*handle].f4 = 0;
                        elem->handles[*handle].f8 = 0;
                        status = s_08128964;
                        }
                    } else {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812ad38);
                    }
                }
                if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812ad70);
                }
            }
            if (prompterSendTTSDomainFlushResp(comp->cdispatcher, resp, status) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812aedc);
                GCFStruct_FreeGCFStruct(resp);
                ret = 1;
            }
        }
    }
    return ret;
}
