/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

int playerStartAbort2AudioOut(struct PromptInst *inst) __asm__("FUN_0806202c");

extern char s_08131ef4[], s_08131f3c[], s_08131f84[], s_08131fc8[], s_08132010[], s_08132058[], s_0813209c[],
    s_081320dc[];

int playerStartAbort2AudioOut(struct PromptInst *inst)
{
    int ret = 1;
    struct PlayDec *dec = 0;
    void *io = 0;

    if (inst != 0 && inst->cdispatcher != 0) {
        if (playerPlayerDecoderInit(&dec, inst) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08131ef4);
            ret = 4;
        } else {
            if (playerGetAmxBuffer2Play(&io, dec, 4) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08131f3c);
            } else if (StarRec_PAL_SemaWait(dec->aoWindowSema) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08131f84);
                if (playerReleaseAmxBuffer(&io, dec) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08132010);
                }
            } else if (playerSendAmxBuffer2Play(&io, dec) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08131fc8);
                if (playerReleaseAmxBuffer(&io, dec) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08132010);
                }
            } else {
                if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08132058);
                }
                if (inst->f256 == 0) {
                    ret = playerEndAudioOut(inst);
                    if (ret != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0813209c);
                    } else {
                        inst->f256 = 1;
                    }
                }
                if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_081320dc);
                }
            }
            ret = playerPlayerDecoderDeInit(&dec);
        }
    }
    return ret;
}
