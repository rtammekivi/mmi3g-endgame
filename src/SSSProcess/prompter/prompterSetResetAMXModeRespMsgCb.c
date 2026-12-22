/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterSetResetAMXModeRespMsgCb(void *arg, struct GCFStruct *gcf) __asm__("FUN_08054140");

extern char s_0811c938[], s_0811c998[], s_0811c9fc[], s_0811ca3c[], s_0811ca74[], s_0811ca90[], s_0811cacc[],
    s_0811cad4[], s_0811cb18[], s_0811cb30[], s_0811cb4c[], s_0811cba4[], s_0811cbe4[], s_0811cc28[], s_0811cc6c[],
    s_0811ccb0[];

int prompterSetResetAMXModeRespMsgCb(void *arg, struct GCFStruct *gcf)
{
    struct PromptInst *inst = 0;
    const char *err = 0;
    int ret = 0;

    if (arg == 0) {
        ret = 1;
    } else {
        inst = arg;
        if (inst->cdispatcher == 0) {
            ret = 1;
        } else {
            if (inst->wait4ModeSwitch == 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0811c938);
                ret = 1;
            } else if (inst->amxModeMutex == 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0811c998);
                ret = 1;
            } else if (gcf == 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0811c9fc);
                ret = 1;
            } else if (gcf->type != 2) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0811ca3c);
                ret = 1;
            } else if (StarRec_PAL_strcmp(*gcf->src, s_0811ca74) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0811ca90);
            } else if (GCFStruct_GetIdentifier(gcf, s_0811cacc, &err) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0811cad4);
            } else {
                if (StarRec_PAL_strcmp(err, s_0811cb18) != 0) {
                    if (StarRec_PAL_strcmp(err, s_0811cb30) != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0811cb4c);
                    } else {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0811cba4);
                    }
                }
                if (StarRec_PAL_MutexWait(inst->amxModeMutex) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_0811cbe4);
                }
                if (inst->setPending == 1) {
                    if (StarRec_PAL_strcmp(err, s_0811cb18) != 0) {
                        if (StarRec_PAL_strcmp(err, s_0811cb30) != 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0811cb4c);
                            inst->setFailed = 1;
                        } else {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0811cba4);
                            inst->setFailed = 1;
                        }
                    } else
                        inst->setFailed = 0;
                    inst->setPending = 0;
                    if (inst->setWaiting == 1) {
                        if (StarRec_PAL_SemaSignal(inst->wait4ModeSwitch) != 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0811cc28);
                        } else
                            inst->setWaiting = 0;
                    }
                } else if (inst->resetPending == 1) {
                    if (StarRec_PAL_strcmp(err, s_0811cb18) != 0) {
                        if (StarRec_PAL_strcmp(err, s_0811cb30) != 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0811cb4c);
                            inst->resetFailed = 1;
                        } else {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0811cba4);
                            inst->resetFailed = 1;
                        }
                    } else
                        inst->resetFailed = 0;
                    inst->resetPending = 0;
                    if (inst->resetWaiting == 1) {
                        if (StarRec_PAL_SemaSignal(inst->wait4ModeSwitch) != 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0811cc28);
                        } else
                            inst->resetWaiting = 0;
                    }
                } else {
                    inst->resetFailed = 0;
                    inst->setFailed = 0;
                    inst->resetPending = 0;
                    inst->setPending = 0;
                    CDispatcher_SendInfo2Router(inst->cdispatcher, s_0811cc6c);
                }
                if (StarRec_PAL_MutexSignal(inst->amxModeMutex) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_0811ccb0);
                }
            }
        }
    }
    return ret;
}
