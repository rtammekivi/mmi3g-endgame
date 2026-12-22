/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

int playerStartDirectTTS(struct PromptInst *inst, char *text) __asm__("FUN_08063464");

extern char s_0813392c[], s_0813398c[], s_081339d8[], s_08133a20[], s_08133a6c[];

int playerStartDirectTTS(struct PromptInst *inst, char *text)
{
    int ret = 0;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 1;
    } else if (inst->shutdownMutex == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_0813392c);
        ret = 1;
    } else if (text == 0) {
        ret = 1;
        CDispatcher_SendError2Router(inst->cdispatcher, s_0813398c);
    } else {
        if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_081339d8);
        }
        if (inst->shutdownRunning != 1 && inst->f252 != 1 && inst->aborted != 1) {
            if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08133a20);
            }
            ret = playerPlayTTS(text, inst);
            if (ret != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08133a6c);
            }
        } else {
            if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08133a20);
            }
        }
    }
    return ret;
}
