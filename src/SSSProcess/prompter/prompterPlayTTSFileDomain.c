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
int StarRec_DecoderMgr_SetParam(void *mgr, void *decoder, const char *name, const char *value) __asm__("FUN_0809e9a0");

extern char s_08128744[], s_081287bc[], s_08128964[], s_0812941c[], s_08129a10[], s_08129d0c[], s_08129d7c[],
    s_08129dbc[], s_0812c03c[], s_0812c074[], s_0812c0b4[], s_0812c0e8[], s_0812c12c[], s_0812c164[], s_0812c1a8[],
    s_0812c1e8[], s_0812c21c[], s_0812c258[], s_0812c294[], s_0812c2d8[], s_0812c320[], s_0812c384[], s_0812c3e4[],
    s_0812c3fc[], s_0812c464[];

extern cha;

static inline int prompterSendPlayTTSFileDomainResp(void *cdispatcher, struct GCFStruct *gcf, const char *status)
{
    int ret = 1;

    if (cdispatcher == 0) {
        ret = 6;
    } else if (gcf == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812c320);
        ret = 6;
    } else if (status == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812c384);
        ret = 6;
    } else if (prompterSetErrorAndSendResp(cdispatcher, gcf, s_0812c3e4, status) != 1) {
        CDispatcher_SendError2Router(cdispatcher, s_0812c3fc);
        ret = 9;
    }
    return ret;
}

int prompterPlayTTSFileDomain(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805d490");

int prompterPlayTTSFileDomain(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    struct GCFStruct *resp = 0;
    const char *status = s_08128744;
    const char *name = 0;
    const char *domain = 0;
    const char *file = 0;
    const char *type = 0;
    int ret = 0;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812c03c);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812941c);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812941c);
            ret = 1;
        } else {
            if (GCFStruct_GetString(gcf, s_081287bc, &domain) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812c074);
            } else if (StarRec_PAL_strlen(domain) == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812c0b4);
            } else if (GCFStruct_GetString(gcf, s_08129d0c, &file) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812c0e8);
            } else if (StarRec_PAL_strlen(file) == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812c12c);
            } else if (GCFStruct_GetIdentifier(gcf, s_08129d7c, &type) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812c164);
            } else if (prompterGetPrompterInstance(comp, domain, &inst, &name) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812c1a8);
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812c1e8);
            } else {
                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812c21c);
                }
                if (inst->running == 1) {
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812c258);
                    }
                    status = s_08129a10;
                } else {
                    inst->running = 1;
                    inst->runningDomain = name;
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812c258);
                    } else if (StarRec_DecoderMgr_SetParam(inst->f100, inst->ttsDecoder, s_08129dbc, type) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812c294);
                        if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812c21c);
                        }
                        inst->running = 0;
                        inst->runningDomain = 0;
                        if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812c258);
                        }
                    } else if (prompterPlay_StartPrompterThread(inst, 3, file, StarRec_PAL_strlen(file) + 1, 0) != 1) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812c2d8);
                        if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812c21c);
                        }
                        inst->running = 0;
                        inst->runningDomain = 0;
                        if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812c258);
                        }
                    } else {
                        status = s_08128964;
                    }
                }
            }
            if (prompterSendPlayTTSFileDomainResp(comp->cdispatcher, resp, status) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812c464);
                GCFStruct_FreeGCFStruct(resp);
                ret = 1;
            }
        }
    }
    return ret;
}
