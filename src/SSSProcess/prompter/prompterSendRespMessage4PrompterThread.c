/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int StarRec_PAL_SemaWait(void *s);
int prompterSetResetAMXMode(struct PromptInst *inst, int option) __asm__("FUN_08054a6c");
int prompterSendPlayTTSResp(struct GCFStruct *gcf, void *cdispatcher, const char *status) __asm__("FUN_0805ba78");
int prompterSendPlayTTSFileResp(struct GCFStruct *gcf, void *cdispatcher, const char *status) __asm__("FUN_0805bd94");
int prompterSendPlayVoiceMemoResp(struct GCFStruct *gcf, void *cdispatcher, const char *status) __asm__("FUN_0805c140");
int prompterSendPromptResp(struct GCFStruct *gcf, void *cdispatcher, const char *status, int selected,
                           const char *text) __asm__("FUN_0805e858");
int prompterSendPlayTTSWaitDomainResp(struct GCFStruct *gcf, void *cdispatcher,
                                      const char *status) __asm__("FUN_0805b098");
int prompterSendAbortPlayTTSDomainResp(struct GCFStruct *gcf, void *cdispatcher,
                                       const char *status) __asm__("FUN_0805b538");

struct PromptThreadData {
    int id;
    struct PromptInst *inst;
};

int prompterSendRespMessage4PrompterThread(struct PromptInst *inst, struct PromptThreadData *data,
                                           const char *status) __asm__("FUN_0805e91c");

extern char s_08128964[], s_0812dfc4[], s_0812e024[], s_0812e06c[], s_0812e0b4[], s_0812e100[], s_0812e148[],
    s_0812e194[], s_0812e1dc[], s_0812e230[], s_0812e270[], s_0812e2c4[], s_0812e300[], s_0812e34c[], s_0812e39c[],
    s_0812e3ec[], s_0812e3f0[], s_0812e438[], s_0812e490[], s_0812e4d8[], s_0812e52c[];

extern char s_0811c434[], s_0811c450[], s_0811c460[], s_0811c4d4[], s_0811c628[];

int prompterSendRespMessage4PrompterThread(struct PromptInst *inst, struct PromptThreadData *data, const char *status)
{
    int ret = 0;
    int res = 1;

    if (inst != 0 && inst->cdispatcher != 0) {
        if (inst->runningMutex == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_0812dfc4);
        } else if (data == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_0812e024);
        } else if (status == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_0812e06c);
        } else {
            if (inst->setFailed == 0) {
                if (prompterSetResetAMXMode(inst, 0) != 1) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_0812e0b4);
                } else {
                    if (StarRec_PAL_MutexWait(inst->amxModeMutex) != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0812e100);
                    }
                    inst->resetWaiting = 1;
                    if (StarRec_PAL_MutexSignal(inst->amxModeMutex) != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0812e148);
                    }
                    if (StarRec_PAL_SemaWait(inst->wait4ModeSwitch) != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0812e194);
                    }
                    if (StarRec_PAL_MutexWait(inst->amxModeMutex) != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0812e1dc);
                    }
                    inst->resetWaiting = 0;
                    if (inst->resetFailed == 1) {
                        inst->resetFailed = 0;
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0812e230);
                    }
                    if (StarRec_PAL_MutexSignal(inst->amxModeMutex) != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0812e270);
                    }
                }
            } else {
                inst->setFailed = 0;
                CDispatcher_SendError2Router(inst->cdispatcher, s_0812e2c4);
            }
            if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0812e100);
            }
            if (data->inst->gcf == 0) {
                res = 1;
            } else {
                if (StarRec_PAL_strcmp(s_0811c450, data->inst->gcf->src[0]) == 0) {
                    res = prompterSendPlayTTSResp(data->inst->gcf, data->inst->cdispatcher, status);
                    if (res != 1) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0812e300);
                    }
                } else if (StarRec_PAL_strcmp(s_0811c460, data->inst->gcf->src[0]) == 0) {
                    res = prompterSendPlayTTSFileResp(data->inst->gcf, data->inst->cdispatcher, status);
                    if (res != 1) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0812e34c);
                    }
                } else if (StarRec_PAL_strcmp(s_0811c4d4, data->inst->gcf->src[0]) == 0) {
                    res = prompterSendPlayVoiceMemoResp(data->inst->gcf, data->inst->cdispatcher, status);
                    if (res != 1) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0812e39c);
                    }
                } else if (StarRec_PAL_strcmp(s_0811c434, data->inst->gcf->src[0]) == 0) {
                    res = prompterSendPromptResp(data->inst->gcf, data->inst->cdispatcher, status, 0, s_0812e3ec);
                    if (res != 1) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0812e3f0);
                    }
                } else {
                    res = 9;
                    if (StarRec_PAL_strcmp(s_0811c628, data->inst->gcf->src[0]) == 0) {
                    res = prompterSendPromptResp(data->inst->gcf, data->inst->cdispatcher, status, 0, s_0812e3ec);
                    if (res != 1) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0812e438);
                    }
                    }
                }
            }
            if (res != 1) {
                GCFStruct_FreeGCFStruct(data->inst->gcf);
                CDispatcher_SendError2Router(inst->cdispatcher, s_0812e490);
            } else {
                ret = 1;
            }
            if (inst->waitPending == 1) {
                if (data->inst->waitRespGcf != 0) {
                    if (prompterSendPlayTTSWaitDomainResp(data->inst->waitRespGcf, data->inst->cdispatcher,
                                                          status) != 1) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0812e4d8);
                        GCFStruct_FreeGCFStruct(data->inst->waitRespGcf);
                    }
                    data->inst->waitRespGcf = 0;
                }
                inst->waitPending = 0;
            }
            if (inst->aborted == 1) {
                if (data->inst->abortRespGcf != 0) {
                    if (prompterSendAbortPlayTTSDomainResp(data->inst->abortRespGcf, data->inst->cdispatcher,
                                                           s_08128964) != 1) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0812e52c);
                        GCFStruct_FreeGCFStruct(data->inst->abortRespGcf);
                    }
                    data->inst->abortRespGcf = 0;
                }
                inst->aborted = 0;
            }
            inst->running = 0;
            inst->domainPromptRunning = 0;
            inst->f256 = 0;
            data->inst->gcf = (void *)(inst->runningDomain = 0);
            if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0812e148);
            }
        }
    }
    return ret;
}
