/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

struct PreProcTTSData {
    void *data;
    unsigned int len;
};

extern char s_08132e80[], s_08132ee4[], s_08132f34[], s_08132f88[], s_08132fd4[], s_08133024[], s_08133080[],
    s_081330d4[], s_08133128[], s_08133168[], s_081331ac[], s_081331f4[], s_08133238[], s_08133278[], s_081332b8[],
    s_081332fc[], s_0813333c[], s_0813337c[], s_081333c4[], s_08133404[], s_0813344c[], s_081334a8[];

static inline int playerPlayPreProcTTS(struct PromptInst *inst, struct PreProcTTSData data)
{
    struct PlayDec *dec = 0;
    void *amx = 0;
    void *io = 0;
    int found = 0;
    unsigned int i = 0;
    int ret = 0;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 1;
    } else if (inst->shutdownMutex == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08133024);
        ret = 1;
    } else if (inst->f116 == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08133080);
        ret = 1;
    } else if (data.len == 0) {
        CDispatcher_SendError2Router(*(void *volatile *)&inst->cdispatcher, s_081330d4);
        ret = 1;
    } else {
        for (; inst->params->decoders[i].name != 0 && found != 1; i++) {
            if (StarRec_PAL_strcmp(inst->params->decoders[i].name, inst->f116) == 0) {
                found = 1;
                if (StarRec_IoMemInit(&io, data.data, data.len, data.len, 0, 2) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08133128);
                    ret = 4;
                } else {
                    if (playerPlayerDecoderInit(&dec, inst) != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_08133168);
                        ret = 4;
                    } else {
                        dec->f4 = inst->ttsDecoder;
                        if (playerGetAmxBuffer2Play(&amx, dec, 0) != 0) {
                            if (dec->f40 == 1) {
                                if (playerRemoveLastSetMarkerLL(inst) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_081331ac);
                                }
                                dec->f40 = 0;
                            }
                            CDispatcher_SendError2Router(inst->cdispatcher, s_081331f4);
                            ret = 4;
                        } else {
                            if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
                                CDispatcher_SendError2Router(inst->cdispatcher, s_08133238);
                            }
                            if (inst->shutdownRunning == 0 && inst->aborted == 0 && inst->f252 == 0) {
                                if (playerStartDecode(io, amx, dec) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_08133278);
                                    ret = 4;
                                    inst->job = 0;
                                    if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_081332b8);
                                    }
                                } else {
                                    inst->job = dec->f4;
                                    if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_081332b8);
                                    }
                                    if (StarRec_PAL_SemaWait(dec->fragmentSema) != 0) {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_081332fc);
                                        ret = 4;
                                    }
                                    if (dec->f44 == 1) {
                                        dec->f44 = 0;
                                        ret = 4;
                                    }
                                    if (inst->job != 0) {
                                        if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
                                            CDispatcher_SendError2Router(inst->cdispatcher, s_08133238);
                                        }
                                        inst->job = 0;
                                        if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                            CDispatcher_SendError2Router(inst->cdispatcher, s_081332b8);
                                        }
                                    }
                                }
                            } else {
                                StarRec_PAL_SemaWait(dec->aoWindowSema);
                                if (playerReleaseAmxBuffer(&amx, dec) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_0813333c);
                                }
                                if (dec->f40 == 1) {
                                    if (playerRemoveLastSetMarkerLL(inst) != 0) {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_081331ac);
                                    }
                                    dec->f40 = 0;
                                }
                                if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_081332b8);
                                }
                            }
                        }
                        if (playerPlayerDecoderDeInit(&dec) != 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0813337c);
                            ret = 4;
                        }
                    }
                    if (StarRec_IoMemClose(&io) != 0) {
                        ret = 4;
                        CDispatcher_SendError2Router(inst->cdispatcher, s_081333c4);
                    }
                }
            }
        }
        if (i == 0) {
            ret = 4;
            CDispatcher_SendError2Router(inst->cdispatcher, s_08133404);
        } else if (found != 1) {
            ret = 4;
            CDispatcher_SendError2Router(inst->cdispatcher, s_0813344c);
        }
    }
    return ret;
}

int playerStartPlayPreProcTTS(struct PromptInst *inst, void *data, unsigned int len) __asm__("FUN_08062d7c");

int playerStartPlayPreProcTTS(struct PromptInst *inst, void *data, unsigned int len)
{
    int ret = 0;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 1;
    } else if (inst->shutdownMutex == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08132e80);
        ret = 1;
    } else if (data == 0) {
        ret = 1;
        CDispatcher_SendError2Router(inst->cdispatcher, s_08132ee4);
    } else if (len == 0) {
        ret = 1;
        CDispatcher_SendError2Router(inst->cdispatcher, s_08132f34);
    } else {
        if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08132f88);
        }
        if (inst->shutdownRunning != 1 && inst->f252 != 1 && inst->aborted != 1) {
            if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08132fd4);
            }
            ret = playerPlayPreProcTTS(inst, (struct PreProcTTSData){ data, len });
            if (ret != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_081334a8);
            }
        } else {
            if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08132fd4);
            }
        }
    }
    return ret;
}
