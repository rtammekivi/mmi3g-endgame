/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

int Recorder_MemoAccessRequest(void *rec, const char *name, const char **dec, void **file) __asm__("FUN_0808c0b4");
int Recorder_MemoAccessRelease(void *rec) __asm__("FUN_0808c7f0");

extern char s_081327d8[], s_08132840[], s_08132890[], s_081328e0[], s_08132930[], s_08132984[], s_081329d4[], s_08132a28[], s_08132a68[], s_08132aa4[], s_081327d0[], s_08132aa8[], s_08132adc[], s_08132b18[], s_08132b54[], s_08132b94[], s_08132bcc[], s_08132c00[], s_08132c38[], s_08132c70[], s_08132ca8[], s_08132ce4[], s_08132d1c[], s_08132d5c[], s_08132de0[], s_08132e2c[];

static inline int playerPlayVoiceMemo(struct PromptInst *inst, const char *decName, void *file)
{
    struct PlayDec *dec = 0;
    void *amx = 0;
    const char *name = 0;
    int found = 0;
    int listError = 0;
    int empty = 0;
    int isPcm = 0;
    int ret = 0;
    const char *decoder;
    unsigned int i;
    int err;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 1;
    } else if (inst->shutdownMutex == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08132984);
        ret = 1;
    } else if ((void *)inst->f16 == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_081329d4);
        ret = 1;
    } else if (decName == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08132a28);
        ret = 1;
    } else if (file == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08132a68);
        ret = 1;
    } else {
        if (StarRec_PAL_strcmp(decName, s_08132aa4) == 0) {
            decoder = s_081327d0;
            isPcm = 1;
        } else
            decoder = decName;
        if (StarRec_LL_getFirst((void *)inst->f16, &name) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08132aa8);
            ret = 4;
        } else {
            while (name != 0) {
                if (StarRec_PAL_strcmp(decoder, name) == 0) {
                    name = 0;
                    found = 1;
                } else {
                    name = 0;
                    err = StarRec_LL_getNext((void *)inst->f16, &name);
                    if (err != 0 && err != 3) {
                        ret = 4;
                        CDispatcher_SendError2Router(inst->cdispatcher, s_08132aa8);
                        name = 0;
                        listError = 1;
                    }
                }
            }
            if (found == 1) {
                found = 0;
                for (i = 0; inst->params->decoders[i].name != 0 && !found; i++) {
                    if (StarRec_PAL_strcmp(inst->params->decoders[i].name, decoder) == 0)
                        found = 1;
                }
            }
            if (found == 1) {
                if (playerPlayerDecoderInit(&dec, inst) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08132adc);
                    ret = 4;
                } else {
                    dec->f4 = (char *)decoder;
                    if (playerGetAmxBuffer2Play(&amx, dec, 0) != 0) {
                        ret = 4;
                        CDispatcher_SendError2Router(inst->cdispatcher, s_08132b18);
                        if (dec->f40 == 1) {
                            if (playerRemoveLastSetMarkerLL(inst) != 0) {
                                CDispatcher_SendError2Router(inst->cdispatcher, s_08132b54);
                            }
                            dec->f40 = 0;
                        }
                    } else {
                        if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_08132b94);
                        }
                        if (inst->shutdownRunning == 0 && inst->aborted == 0 && inst->f252 == 0) {
                            if (isPcm == 1)
                                dec->f36 = file;
                            if (playerStartDecode(file, amx, dec) != 0) {
                                ret = 4;
                                CDispatcher_SendError2Router(inst->cdispatcher, s_08132bcc);
                                inst->job = 0;
                                if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_08132c00);
                                }
                            } else {
                                inst->job = dec->f4;
                                if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_08132c00);
                                }
                                if (StarRec_PAL_SemaWait(dec->fragmentSema) != 0) {
                                    ret = 4;
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_08132c38);
                                }
                                if (dec->f44 == 1) {
                                    dec->f44 = 0;
                                    ret = 4;
                                }
                                if (inst->job != 0) {
                                    if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_08132b94);
                                    }
                                    inst->job = 0;
                                    if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_08132c00);
                                    }
                                }
                            }
                        } else {
                            StarRec_PAL_SemaWait(dec->aoWindowSema);
                            if (playerReleaseAmxBuffer(&amx, dec) != 0) {
                                CDispatcher_SendError2Router(inst->cdispatcher, s_08132c70);
                            }
                            if (dec->f40 == 1) {
                                if (playerRemoveLastSetMarkerLL(inst) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_08132b54);
                                }
                                dec->f40 = 0;
                            }
                            if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                CDispatcher_SendError2Router(inst->cdispatcher, s_08132c00);
                            }
                        }
                    }
                    if (playerPlayerDecoderDeInit(&dec) != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_08132ca8);
                        ret = 4;
                    }
                }
            } else if (listError == 0) {
                if (StarRec_LL_isEmpty((void *)inst->f16, &empty) != 0) {
                    ret = 4;
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08132ce4);
                } else if (empty == 1) {
                    ret = 4;
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08132d1c);
                } else {
                    ret = 4;
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08132d5c);
                }
            }
        }
    }
    return ret;
}

int playerStartVoiceMemo(struct PromptInst *inst, const char *memo) __asm__("FUN_080628f4");

int playerStartVoiceMemo(struct PromptInst *inst, const char *memo)
{
    const char *decName = 0;
    void *file = 0;
    int ret = 0;

    if (inst == 0) {
        ret = 1;
    } else if (inst->cdispatcher == 0) {
        ret = 1;
    } else if (inst->shutdownMutex == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_081327d8);
        ret = 1;
    } else if (memo == 0) {
        ret = 1;
        CDispatcher_SendError2Router(inst->cdispatcher, s_08132840);
    } else {
        if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08132890);
        }
        if (inst->shutdownRunning != 1 && inst->f252 != 1 && inst->aborted != 1) {
            if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_081328e0);
            }
            if (Recorder_MemoAccessRequest(inst->recorder, memo, &decName, &file) != 0) {
                ret = 4;
                CDispatcher_SendError2Router(inst->cdispatcher, s_08132930);
            } else {
                if (playerPlayVoiceMemo(inst, decName, file) != 0) {
                    ret = 4;
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08132de0);
                }
                if (Recorder_MemoAccessRelease(inst->recorder) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08132e2c);
                }
            }
        } else {
            if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_081328e0);
            }
        }
    }
    return ret;
}
