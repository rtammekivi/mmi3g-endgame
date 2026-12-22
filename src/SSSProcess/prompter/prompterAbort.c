/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterSendPrompterMessage(struct PromptInst *inst, int id) __asm__("FUN_08053e3c");
int playerPauseAudioOut(struct PromptInst *inst, int pause) __asm__("FUN_08061e94");
int StarRec_DecoderMgr_Abort(void *mgr, void *job) __asm__("FUN_0809e920");

int prompterAbort(struct PromptInst *inst) __asm__("FUN_0805614c");

extern char s_08120e50[], s_08120e9c[], s_08120edc[], s_08120f0c[], s_08120f3c[], s_08120f70[], s_08120fa4[];

int prompterAbort(struct PromptInst *inst)
{
    int ret = 1;
    int rc = 0;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 6;
    } else if (inst->amxModeMutex == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08120e50);
        ret = 6;
    } else if (inst->f100 == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08120e9c);
        ret = 6;
    } else {
        if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08120edc);
        }
        if (inst->shutdownRunning == 1 || inst->f252 == 1) {
            inst->aborted = 0;
        } else {
            inst->aborted = 1;
            if (inst->paused == 1) {
                if (playerPauseAudioOut(inst, 0) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08120f0c);
                }
                inst->paused = 0;
            }
            ret = prompterSendPrompterMessage(inst, 7);
            if (ret != 1) {
                ret = 9;
                CDispatcher_SendError2Router(inst->cdispatcher, s_08120f3c);
            }
            if (inst->job != 0) {
                rc = StarRec_DecoderMgr_Abort(inst->f100, inst->job);
                if (rc != 0 && rc != 2) {
                    ret = 9;
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08120f70);
                }
            }
        }
        if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08120fa4);
        }
    }
    return ret;
}
