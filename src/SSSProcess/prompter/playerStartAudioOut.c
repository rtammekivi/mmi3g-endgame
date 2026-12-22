/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

int playerStartAudioOut(struct PromptInst *inst) __asm__("FUN_08062234");

extern char s_08132288[], s_081322c8[], s_08132308[], s_08132348[], s_0813238c[], s_081323cc[], s_0813240c[];

int playerStartAudioOut(struct PromptInst *inst)
{
    struct PlayDec *dec = 0;
    void *io = 0;
    int ret = 0;

    if (inst == 0 || inst->cdispatcher == 0 || inst->shutdownMutex == 0) {
        ret = 1;
    } else {
        inst->f192 = 0;
        if (playerPlayerDecoderInit(&dec, inst) != 0) {
            ret = 4;
            CDispatcher_SendError2Router(inst->cdispatcher, s_08132288);
        } else {
            if (playerGetAmxBuffer2Play(&io, dec, 3) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_081322c8);
            } else if (StarRec_PAL_SemaWait(dec->aoWindowSema) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08132308);
                if (playerReleaseAmxBuffer(&io, dec) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_0813238c);
                }
            } else if (playerSendAmxBuffer2Play(&io, dec) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08132348);
                if (playerReleaseAmxBuffer(&io, dec) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_0813238c);
                }
            } else {
                if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_081323cc);
                }
                inst->f256 = 0;
                if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_0813240c);
                }
            }
            ret = playerPlayerDecoderDeInit(&dec);
        }
    }
    return ret;
}
