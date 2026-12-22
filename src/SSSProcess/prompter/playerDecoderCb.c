/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

void StarRec_PAL_msleep(unsigned int ms);
int StarRec_IoRead(void *io, void *p, unsigned int n, unsigned int *got);
int StarRec_DecoderMgr_SetOutput(void *mgr, const char *decoder, void *io) __asm__("FUN_0809e8d8");
int StarRec_DecoderMgr_Stop(void *mgr, const char *decoder) __asm__("FUN_0809e920");

void playerDecoderCb(void *arg, void *io, int event) __asm__("FUN_08062438");

void playerDecoderCb(void *arg, void *io, int event)
{
    struct PlayDec *dec = 0;
    unsigned int pos = 0;
    unsigned int size;
    unsigned int got;
    char *text;

    if (arg == 0)
        return;
    dec = arg;
    if (dec->decoderMgr == 0)
        return;
    if (dec->f4 == 0 || dec->aoWindowSema == 0 || dec->fragmentSema == 0)
        return;
    switch (event) {
    case 1:
        if (io != 0) {
            if (StarRec_PAL_SemaWait(dec->aoWindowSema) == 0) {
                ((struct PromptInst *)dec->inst)->f192++;
                if ((unsigned int)dec->f52 <= dec->f48)
                    playerSetNumPacketDecodedMarkerLL(dec->inst);
                if (playerSendAmxBuffer2Play(&io, dec) == 0) {
                    StarRec_PAL_msleep(0);
                    if (playerGetAmxBuffer2Play(&io, dec, 0) == 0) {
                        if (StarRec_DecoderMgr_SetOutput(dec->decoderMgr, dec->f4, io) != 0) {
                            StarRec_PAL_SemaWait(dec->aoWindowSema);
                            playerReleaseAmxBuffer(&io, dec);
                        }
                    }
                } else {
                    playerReleaseAmxBuffer(&io, dec);
                }
            } else {
                playerReleaseAmxBuffer(&io, dec);
            }
        }
        break;
    case 2:
        if (io == 0)
            break;
    case 4:
        if (io != 0) {
            if (StarRec_PAL_SemaWait(dec->aoWindowSema) == 0) {
                if (StarRec_IoTell(io, &pos) == 0) {
                    if (pos == 0) {
                        ((struct PromptInst *)dec->inst)->f192++;
                        if ((unsigned int)dec->f52 <= dec->f48)
                            playerSetNumPacketDecodedMarkerLL(dec->inst);
                        playerReleaseAmxBuffer(&io, dec);
                    } else {
                        ((struct PromptInst *)dec->inst)->f192++;
                        if ((unsigned int)dec->f52 <= dec->f48)
                            playerSetNumPacketDecodedMarkerLL(dec->inst);
                        if (playerSendAmxBuffer2Play(&io, dec) != 0)
                            playerReleaseAmxBuffer(&io, dec);
                    }
                }
            }
        }
        StarRec_PAL_SemaSignal(dec->fragmentSema);
        break;
    case 5:
        dec->f44 = 1;
        StarRec_DecoderMgr_Stop(dec->decoderMgr, dec->f4);
        break;
    case 6:
        if (dec->inst != 0 && ((struct PromptInst *)dec->inst)->cdispatcher != 0) {
            text = 0;
            got = 0;
            size = 0;
            if (StarRec_IoSeek(io, 0, 2) == 0) {
                if (StarRec_IoTell(io, &size) == 0) {
                    if (StarRec_IoSeek(io, 0, 0) == 0) {
                        text = internStarRec_PAL_calloc(size, 1);
                        if (text != 0) {
                            if (StarRec_IoRead(io, text, size, &got) == 0) {
                                if (size == got)
                                    CDispatcher_SendInfo2Router(((struct PromptInst *)dec->inst)->cdispatcher, text);
                            }
                        }
                        if (text != 0)
                            internStarRec_PAL_free(text);
                    }
                }
            }
        }
        break;
    }
}
