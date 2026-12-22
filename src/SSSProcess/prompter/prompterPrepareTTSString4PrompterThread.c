/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

struct PromptTtsData {
    int f0;
    struct PromptInst *inst;
    int f8[4];
    const char *data;
    int f28;
    struct PromptPreProc *elem;
};

struct PromptPreProc {
    int status;
    void *data;
    unsigned int size;
};

int StarRec_DecoderMgr_GetParam(void *mgr, void *decoder, const char *name, void *value,
                                void *size) __asm__("FUN_0809ea00");
int prompterSendPlayTTSWaitDomainResp(struct GCFStruct *gcf, void *cdispatcher,
                                      const char *status) __asm__("FUN_0805b098");
int prompterSendAbortPlayTTSDomainResp(struct GCFStruct *gcf, void *cdispatcher,
                                       const char *status) __asm__("FUN_0805b538");

int prompterPrepareTTSString4PrompterThread(struct PromptInst *inst,
                                            struct PromptTtsData *data) __asm__("FUN_0805b5a4");

extern char s_08128964[], s_08128e6c[], s_08128ecc[], s_08128f24[], s_08128f7c[], s_08128fc4[], s_0812901c[],
    s_08129068[], s_081290b4[], s_08129104[], s_0812915c[], s_08129168[], s_081291b8[], s_0812921c[], s_08129260[],
    s_081292b8[], s_08129300[], s_08129354[];

int prompterPrepareTTSString4PrompterThread(struct PromptInst *inst, struct PromptTtsData *data)
{
    int ret = 0;
    int ok = 0;

    if (inst != 0 && inst->cdispatcher != 0) {
        if (inst->runningMutex == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08128e6c);
        } else if (inst->f100 == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08128ecc);
        } else if (inst->ttsDecoder == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08128f24);
        } else if (data == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08128f7c);
        } else if (data->elem == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08128fc4);
        } else {
            if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0812901c);
            }
            if (inst->shutdownRunning != 1 && inst->f252 != 1 && inst->aborted != 1) {
                inst->job = inst->ttsDecoder;
                if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08129068);
                }
                if (data->elem->status != 1) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_081290b4);
                } else if (data->elem->data != 0 || data->elem->size != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08129104);
                } else {
                    if (StarRec_DecoderMgr_GetParam(inst->f100, inst->ttsDecoder, s_0812915c, (void *)data->data,
                                                    &data->elem->size) != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_08129168);
                        data->elem->size = 0;
                    } else if (data->elem->size == 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_081291b8);
                    } else {
                        data->elem->data = internStarRec_PAL_calloc(data->elem->size, 1);
                        if (data->elem->data == 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0812921c);
                        } else if (StarRec_DecoderMgr_GetParam(inst->f100, inst->ttsDecoder, s_0812915c,
                                                               data->elem->data, &data->elem->size) != 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_08129260);
                            data->elem->size = 0;
                            internStarRec_PAL_free(data->elem->data);
                            data->elem->data = 0;
                        } else {
                            ok = 1;
                            ret = 1;
                        }
                    }
                }
            } else {
                if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08129068);
                }
            }
            if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0812901c);
            }
            inst->job = 0;
            if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08129068);
            }
            if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_081292b8);
            }
            if (ok == 1)
                data->elem->status = 2;
            else
                data->elem->status = 0;
            inst->running = 0;
            inst->f292 = 0;
            inst->runningDomain = 0;
            if (inst->waitRespGcf != 0) {
                if (prompterSendPlayTTSWaitDomainResp(inst->waitRespGcf, inst->cdispatcher, s_08128964) != 1) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08129300);
                    GCFStruct_FreeGCFStruct(inst->waitRespGcf);
                }
            }
            if (inst->aborted == 1) {
                if (inst->abortRespGcf != 0) {
                    if (prompterSendAbortPlayTTSDomainResp(inst->abortRespGcf, data->inst->cdispatcher,
                                                           s_08128964) != 1) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_08129354);
                        GCFStruct_FreeGCFStruct(inst->abortRespGcf);
                    }
                    inst->abortRespGcf = 0;
                }
                inst->aborted = 0;
            }
            inst->waitPending = 0;
            inst->waitRespGcf = 0;
            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_081292b8);
            }
        }
    }
    return ret;
}
