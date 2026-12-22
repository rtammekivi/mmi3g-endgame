/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

extern char s_081334ec[], s_08133540[], s_08133590[], s_081335c8[], s_0813360c[], s_08133644[], s_08133680[],
    s_081336c0[], s_081336fc[], s_08133734[], s_0813376c[], s_081337a8[], s_081337e4[], s_08133820[], s_08133860[],
    s_08133898[], s_081338d8[];

int playerPlayTTS(char *text, struct PromptInst *inst)
{
    struct PlayDec *dec = 0;
    void *amx = 0;
    void *io = 0;
    int found = 0;
    unsigned int i = 0;
    int ret = 0;
    unsigned int len;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 1;
    } else if (inst->shutdownMutex == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_081334ec);
        ret = 1;
    } else if (inst->f116 == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08133540);
        ret = 1;
    } else if (text == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08133590);
        ret = 1;
    } else if (StarRec_PAL_strlen(text) == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_081335c8);
        ret = 1;
    } else {
        for (; inst->params->decoders[i].name != 0 && found != 1; i++) {
            if (StarRec_PAL_strcmp(inst->params->decoders[i].name, inst->f116) == 0) {
                found = 1;
                len = StarRec_PAL_strlen(text) + 1;
                if (StarRec_IoMemInit(&io, text, len, len, 0, 2) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_0813360c);
                    ret = 4;
                } else {
                    if (playerPlayerDecoderInit(&dec, inst) != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_08133644);
                        ret = 4;
                    } else {
                        dec->f4 = inst->ttsDecoder;
                        if (playerGetAmxBuffer2Play(&amx, dec, 0) != 0) {
                            if (dec->f40 == 1) {
                                if (playerRemoveLastSetMarkerLL(inst) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_08133680);
                                }
                                dec->f40 = 0;
                            }
                            CDispatcher_SendError2Router(inst->cdispatcher, s_081336c0);
                            ret = 4;
                        } else {
                            if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
                                CDispatcher_SendError2Router(inst->cdispatcher, s_081336fc);
                            }
                            if (inst->shutdownRunning == 0 && inst->aborted == 0 && inst->f252 == 0) {
                                if (playerStartDecode(io, amx, dec) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_08133734);
                                    ret = 4;
                                    inst->job = 0;
                                    if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_0813376c);
                                    }
                                } else {
                                    inst->job = dec->f4;
                                    if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_0813376c);
                                    }
                                    if (StarRec_PAL_SemaWait(dec->fragmentSema) != 0) {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_081337a8);
                                        ret = 4;
                                    }
                                    if (dec->f44 == 1) {
                                        dec->f44 = 0;
                                        ret = 4;
                                    }
                                    if (inst->job != 0) {
                                        if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
                                            CDispatcher_SendError2Router(inst->cdispatcher, s_081336fc);
                                        }
                                        inst->job = 0;
                                        if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                            CDispatcher_SendError2Router(inst->cdispatcher, s_0813376c);
                                        }
                                    }
                                }
                            } else {
                                StarRec_PAL_SemaWait(dec->aoWindowSema);
                                if (playerReleaseAmxBuffer(&amx, dec) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_081337e4);
                                }
                                if (dec->f40 == 1) {
                                    if (playerRemoveLastSetMarkerLL(inst) != 0) {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_08133680);
                                    }
                                    dec->f40 = 0;
                                }
                                if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_0813376c);
                                }
                            }
                        }
                        if (playerPlayerDecoderDeInit(&dec) != 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_08133820);
                            ret = 4;
                        }
                    }
                    if (StarRec_IoMemClose(&io) != 0) {
                        ret = 4;
                        CDispatcher_SendError2Router(inst->cdispatcher, s_08133860);
                    }
                }
            }
        }
        if (i == 0) {
            ret = 4;
            CDispatcher_SendError2Router(inst->cdispatcher, s_08133898);
        } else if (found != 1) {
            ret = 4;
            CDispatcher_SendError2Router(inst->cdispatcher, s_081338d8);
        }
    }
    return ret;
}
