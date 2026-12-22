/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **inst,
                                const char **name) __asm__("FUN_080545d0");
int GCFStruct_CreateRespHeader(struct GCFStruct *gcf, struct GCFStruct **resp);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *key, const char **value);
int prompterPlay_StartPrompterThread(struct PromptInst *inst, unsigned int id, const char *data, unsigned int len,
                                     struct GCFStruct *gcf) __asm__("FUN_08056e98");
int StarRec_DecoderMgr_SetParam(void *mgr, void *decoder, const char *name, const char *value) __asm__("FUN_0809e9a0");
int prompterSendPlayTTSFileResp(struct GCFStruct *gcf, void *cdispatcher, const char *status) __asm__("FUN_0805bd94");

int prompterPlayTTSFile(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805be00");

extern char s_08128744[], s_08129a10[], s_08129ba4[], s_08129bd8[], s_08129c04[], s_08129c38[], s_08129c74[],
    s_08129ca0[], s_08129cd4[], s_08129d0c[], s_08129d18[], s_08129d4c[], s_08129d7c[], s_08129d88[], s_08129dbc[],
    s_08129dc4[], s_08129e00[], s_08129e40[], s_08129e8c[], s_08129eb4[], s_08129ef4[], s_08129efc[], s_0811f08c[];

extern char s_0811e534[];

extern cha;

int prompterPlayTTSFile(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    struct GCFStruct *resp = 0;
    const char *domain = 0;
    const char *file = 0;
    const char *type = 0;
    const char *status = 0;
    int ret = 0;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08129ba4);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08129bd8);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08129c04);
            ret = 1;
        } else {
            if (prompterGetPrompterInstance(comp, s_0811e534, &inst, &domain) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08129c38);
                status = s_08128744;
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08129c74);
                status = s_08128744;
            } else {
                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08129ca0);
                }
                if (inst->running == 1) {
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08129cd4);
                    }
                    status = s_08129a10;
                } else {
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08129cd4);
                    }
                    if (GCFStruct_GetString(gcf, s_08129d0c, &file) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08129d18);
                        status = s_08128744;
                    } else if (StarRec_PAL_strlen(file) == 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08129d4c);
                        status = s_08128744;
                    } else if (GCFStruct_GetIdentifier(gcf, s_08129d7c, &type) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08129d88);
                        status = s_08128744;
                    } else if (StarRec_DecoderMgr_SetParam(inst->f100, inst->ttsDecoder, s_08129dbc, type) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08129dc4);
                        status = s_08128744;
                    } else {
                        if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_08129ca0);
                        }
                        if (inst->gcf != 0 || inst->runningDomain != 0 || inst->running == 1) {
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_08129cd4);
                            }
                            if (inst->gcf != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_08129e00);
                                status = s_08128744;
                            } else if (inst->runningDomain != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_08129e40);
                                status = s_08128744;
                            } else {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_08129e8c);
                                status = s_08129a10;
                            }
                        } else {
                            inst->running = 1;
                            inst->gcf = resp;
                            inst->runningDomain = domain;
                            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                CDispatcher_SendError2Router(comp->cdispatcher, s_08129cd4);
                            }
                            if (prompterPlay_StartPrompterThread(inst, 3, file, StarRec_PAL_strlen(file) + 1, 0) != 1) {
                                inst->gcf = 0;
                                inst->runningDomain = 0;
                                CDispatcher_SendError2Router(comp->cdispatcher, s_08129eb4);
                                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_08129ca0);
                                }
                                inst->running = 0;
                                if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_08129cd4);
                                }
                                status = s_08128744;
                                if (StarRec_DecoderMgr_SetParam(inst->f100, inst->ttsDecoder, s_08129ef4,
                                                                s_0811f08c) != 0) {
                                    CDispatcher_SendError2Router(comp->cdispatcher, s_08129dc4);
                                }
                            }
                        }
                    }
                }
            }
            if (status != 0) {
                if (prompterSendPlayTTSFileResp(resp, comp->cdispatcher, status) != 1) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08129efc);
                    GCFStruct_FreeGCFStruct(resp);
                    ret = 1;
                }
            }
            resp = 0;
        }
    }
    return ret;
}
