/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

int playerPauseAudioOut(struct PromptInst *inst, int pause) __asm__("FUN_08061e94");

extern char s_08131cb4[], s_08131cf4[], s_08131d34[], s_08131d78[];

int playerPauseAudioOut(struct PromptInst *inst, int pause)
{
    int kind = 10;
    int ret = 1;
    struct PlayDec *dec = 0;
    void *io = 0;

    if (inst != 0 && inst->cdispatcher != 0) {
        if (playerPlayerDecoderInit(&dec, inst) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08131cb4);
            ret = 4;
        } else {
            if (pause == 1)
                kind = 9;
            if (playerGetAmxBuffer2Play(&io, dec, kind) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08131cf4);
            } else if (playerSendAmxBuffer2Play(&io, dec) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08131d34);
                if (playerReleaseAmxBuffer(&io, dec) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08131d78);
                }
            }
            ret = playerPlayerDecoderDeInit(&dec);
        }
    }
    return ret;
}
