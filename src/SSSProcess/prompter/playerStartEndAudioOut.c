/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

int playerStartEndAudioOut(struct PromptInst *inst) __asm__("FUN_08062164");

extern char s_08132124[], s_0813217c[], s_081321c0[], s_08132204[], s_08132244[];

int playerStartEndAudioOut(struct PromptInst *inst)
{
    int ret = 0;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 1;
    } else if (inst->shutdownMutex == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08132124);
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_0813217c);
        }
        if (inst->shutdownRunning != 1 && inst->f252 != 1 && inst->aborted != 1) {
            if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_081321c0);
            }
            ret = playerEndAudioOut(inst);
            if (ret != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08132204);
            } else {
                inst->f256 = 1;
            }
        } else {
            if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08132244);
            }
        }
    }
    return ret;
}
