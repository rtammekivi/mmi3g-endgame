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
int prompterPlay_StartPrompterThread(struct PromptInst *inst, unsigned int id, const void *data, unsigned int len,
                                     struct GCFStruct *gcf) __asm__("FUN_08056e98");
int StarRec_DecoderMgr_SetParam(void *mgr, void *decoder, const char *name, const char *value) __asm__("FUN_0809e9a0");

extern char s_08128744[], s_081287bc[], s_08128964[], s_08129a10[], s_08129dbc[], s_0812aaf4[], s_0812aedc[],
    s_0812af1c[], s_0812af58[], s_0812af8c[], s_0812afd0[], s_0812b008[], s_0812b04c[], s_0812b098[], s_0812b0dc[],
    s_0812b114[], s_0812b154[], s_0812b194[], s_0812b1e4[], s_0812b22c[], s_0812b278[], s_0812b28c[], s_0812b2d0[],
    s_0812b320[], s_0812b38c[], s_0812b3f4[], s_0812b410[];

extern cha;

static inline int prompterSendPlayTTSDomain_PreparedResp(void *cdispatcher, struct GCFStruct *gcf, const char *status)
{
    int ret = 1;

    if (cdispatcher == 0) {
        ret = 6;
    } else if (gcf == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812b320);
        ret = 6;
    } else if (status == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812b38c);
        ret = 6;
    } else if (prompterSetErrorAndSendResp(cdispatcher, gcf, s_0812b3f4, status) != 1) {
        CDispatcher_SendError2Router(cdispatcher, s_0812b410);
        ret = 9;
    }
    return ret;
}

int prompterPlayTTSDomainPrepared(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805cba8");

int prompterPlayTTSDomainPrepared(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    struct GCFStruct *resp = 0;
    const char *status = s_08128744;
    const char *name = 0;
    const char *domain = 0;
    int *handle = 0;
    int ret = 0;
    struct PromptDomain *elem;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812af1c);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812af58);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812af58);
            ret = 1;
        } else {
            if (GCFStruct_GetString(gcf, s_081287bc, &domain) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812af8c);
            } else if (StarRec_PAL_strlen(domain) == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812afd0);
            } else if (GCFStruct_GetInteger(gcf, s_0812aaf4, &handle) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812b008);
            } else if (*handle < 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812b04c);
            } else if (prompterGetPrompterInstance(comp, domain, &inst, &name) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812b098);
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812b0dc);
            } else {
                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812b114);
                }
                if (inst->running == 1) {
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812b154);
                    }
                    status = s_08129a10;
                } else {
                    elem = prompterGetPreProcDataDomainArrayElem(inst, domain);
                    if (elem == 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812b194);
                    } else if (elem->count <= *handle) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812b1e4);
                    } else {
                        inst->running = 1;
                        inst->runningDomain = name;
                        if (elem->handles[*handle].f0 != 2) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812b22c);
                            inst->running = 0;
                            inst->runningDomain = 0;
                        } else if (StarRec_DecoderMgr_SetParam(inst->f100, inst->ttsDecoder, s_08129dbc,
                                                               s_0812b278) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812b28c);
                            inst->running = 0;
                            inst->runningDomain = 0;
                        } else if (prompterPlay_StartPrompterThread(inst, 6, elem->handles[*handle].f4,
                                                                    elem->handles[*handle].f8, 0) != 1) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812b2d0);
                            inst->running = 0;
                            inst->runningDomain = 0;
                        } else {
                            status = s_08128964;
                        }
                    }
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812b154);
                    }
                }
            }
            if (prompterSendPlayTTSDomain_PreparedResp(comp->cdispatcher, resp, status) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812aedc);
                GCFStruct_FreeGCFStruct(resp);
                ret = 1;
            }
        }
    }
    return ret;
}
