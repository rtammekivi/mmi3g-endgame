/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

int StarRec_LL_getFirst(void *l, void *item);
int StarRec_IoFileClose(void **io);
int playerOpenFile(const char *path, const char *ext, void **file) __asm__("FUN_08061b24");

int playerPlayFile(const char *filename, struct PromptInst *inst) __asm__("FUN_08063730");

extern char s_08133dbc[], s_08133e08[], s_08133e38[], s_08133e68[], s_08133e94[], s_08133eb4[], s_08133ee4[],
    s_08133f14[], s_08133f4c[], s_08133f84[], s_08133fc0[], s_08133ff4[], s_08134024[], s_08134058[], s_08134088[],
    s_081340bc[], s_081340f4[], s_08134128[], s_0813415c[], s_08134194[];

int playerPlayFile(const char *filename, struct PromptInst *inst)
{
    struct PlayDec *dec = 0;
    void *amx = 0;
    void *io = 0;
    const char *name = 0;
    int opened = 0;
    int found = 0;
    int empty = 0;
    int stop = 0;
    int ret = 0;
    int i;
    int rc;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 1;
    } else if (inst->shutdownMutex == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08133dbc);
        ret = 1;
    } else if (filename == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08133e08);
        ret = 1;
    } else if (StarRec_LL_getFirst(inst->f16, &name) != 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08133e38);
        ret = 4;
        name = 0;
    } else {
        while (opened == 0 && name != 0 && !stop) {
            for (i = 0; opened == 0 && inst->params->decoders[i].name != 0 && !stop; i++) {
                if (StarRec_PAL_strcmp(inst->params->decoders[i].name, name) == 0) {
                    found = 1;
                    ret = playerOpenFile(filename, name, &io);
                    if (ret == 0) {
                        opened = 1;
                        if (inst->f180 == 1) {
                            dynstring_t *ds = 0;

                            if (dynstring_init(&ds) != 0) {
                                CDispatcher_SendError2Router(inst->cdispatcher, s_08133e68);
                            } else if (dynstring_append(ds, s_08133e94, filename) != 0) {
                                CDispatcher_SendError2Router(inst->cdispatcher, s_08133eb4);
                            }
                            CDispatcher_SendInfo2Router(inst->cdispatcher, ds->str);
                            if (ds != 0) {
                                if (dynstring_deInit(&ds) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_08133ee4);
                                }
                            }
                        }
                        if (playerPlayerDecoderInit(&dec, inst) != 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_08133f14);
                            ret = 4;
                        } else {
                            dec->f4 = (char *)name;
                            if (playerGetAmxBuffer2Play(&amx, dec, 0) != 0) {
                                ret = 4;
                                CDispatcher_SendError2Router(inst->cdispatcher, s_08133f4c);
                                stop = 1;
                                if (dec->f40 == 1) {
                                    if (playerRemoveLastSetMarkerLL(inst) != 0) {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_08133f84);
                                    }
                                    dec->f40 = 0;
                                }
                            } else {
                                if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_08133fc0);
                                }
                                if (inst->shutdownRunning == 0 && inst->aborted == 0 && inst->f252 == 0) {
                                    if (playerStartDecode(io, amx, dec) != 0) {
                                        ret = 4;
                                        stop = 1;
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_08133ff4);
                                        inst->job = 0;
                                        if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                            CDispatcher_SendError2Router(inst->cdispatcher, s_08134024);
                                        }
                                    } else {
                                        inst->job = dec->f4;
                                        if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                            CDispatcher_SendError2Router(inst->cdispatcher, s_08134024);
                                        }
                                        if (StarRec_PAL_SemaWait(dec->fragmentSema) != 0) {
                                            ret = 4;
                                            CDispatcher_SendError2Router(inst->cdispatcher, s_08134058);
                                            stop = 1;
                                        }
                                        if (dec->f44 == 1) {
                                            dec->f44 = 0;
                                            ret = 4;
                                            stop = 1;
                                        }
                                        if (inst->job != 0) {
                                            if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
                                                CDispatcher_SendError2Router(inst->cdispatcher, s_08133fc0);
                                            }
                                            inst->job = 0;
                                            if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                                CDispatcher_SendError2Router(inst->cdispatcher, s_08134024);
                                            }
                                        }
                                    }
                                } else {
                                    StarRec_PAL_SemaWait(dec->aoWindowSema);
                                    if (playerReleaseAmxBuffer(&amx, dec) != 0) {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_08134088);
                                    }
                                    if (dec->f40 == 1) {
                                        if (playerRemoveLastSetMarkerLL(inst) != 0) {
                                            CDispatcher_SendError2Router(inst->cdispatcher, s_08133f84);
                                        }
                                        dec->f40 = 0;
                                    }
                                    if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_08134024);
                                    }
                                }
                            }
                            if (playerPlayerDecoderDeInit(&dec) != 0) {
                                CDispatcher_SendError2Router(inst->cdispatcher, s_081340bc);
                                ret = 4;
                            }
                        }
                        if (StarRec_IoFileClose(&io) != 0) {
                            ret = 4;
                            CDispatcher_SendError2Router(inst->cdispatcher, s_081340f4);
                        }
                    } else if (ret != 3) {
                        stop = 1;
                    }
                }
            }
            name = 0;
            rc = StarRec_LL_getNext(inst->f16, &name);
            if (rc != 0 && rc != 3) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08133e38);
                ret = 4;
                name = 0;
            }
        }
        if (opened == 0) {
            if (StarRec_LL_isEmpty(inst->f16, &empty) != 0) {
                ret = 4;
                CDispatcher_SendError2Router(inst->cdispatcher, s_08134128);
            } else if (empty == 1) {
                ret = 4;
                CDispatcher_SendError2Router(inst->cdispatcher, s_0813415c);
            } else if (found != 0) {
                ret = 3;
            } else {
                ret = 4;
                CDispatcher_SendError2Router(inst->cdispatcher, s_08134194);
            }
        }
    }
    return ret;
}
