/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

int StarRec_PAL_strcmp(const char *a, const char *b);
int prompterGetPromptText(struct PromptInst *inst, int id, const char **text) __asm__("FUN_08053ee4");
int SSVERulePatternList_LookUp4IncompleteEncodedVEPrompt(void *list, int rule, const char *category, int first,
                                                         void **io) __asm__("FUN_080706d4");
int SSVERulePatternList_GetFileName4Rule(void *list, int rule, const char *category,
                                         char **fileName) __asm__("FUN_080703f0");
int SSVERulePatternList_RequireVEPrompt(void *list, const char *fileName, int *require) __asm__("FUN_08070bc8");
int playerSendErrorMsg2Router(struct PromptInst *inst, const char *first, const char *second) __asm__("FUN_08061880");
int playerPlayFile(const char *filename, struct PromptInst *inst) __asm__("FUN_08063730");

struct PlayVEParam {
    int category;
    int number;
};

extern char s_081327d0[], s_081344a8[], s_081348f0[], s_08134df4[], s_08134e44[], s_08134e9c[], s_08134ed0[],
    s_08134f10[], s_08134f4c[], s_08134f84[], s_08134fc0[], s_08134ff8[], s_08135034[], s_08135080[], s_081350bc[],
    s_08135108[], s_08135130[], s_08135164[], s_0813518c[], s_081351c0[], s_081351f4[], s_0813522c[], s_08135264[],
    s_08135298[], s_081352e8[], s_08135350[], s_081353a4[], s_081353fc[], s_08135450[], s_081354a0[], s_081354ec[],
    s_0813553c[], s_0813558c[], s_081355dc[], s_08135634[], s_0813568c[], s_081356d4[], s_08135708[];

static inline int playerPlayIncompleteEncodedVEPrompt(void *in, struct PromptInst *inst)
{
    struct PlayDec *dec = 0;
    void *amx = 0;
    int i = 0;
    int empty = 1;
    int found = 0;
    int ret = 0;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 1;
    } else if (inst->shutdownMutex == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_081352e8);
        ret = 1;
    } else {
        for (; inst->params->decoders[i].name != 0 && !found; i++) {
            empty = 0;
            if (StarRec_PAL_strcmp(inst->params->decoders[i].name, s_081327d0) == 0) {
                found = 1;
                if (playerPlayerDecoderInit(&dec, inst) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08135350);
                } else {
                    dec->f4 = s_081327d0;
                    if (playerGetAmxBuffer2Play(&amx, dec, 0) != 0) {
                        if (dec->f40 == 1) {
                            if (playerRemoveLastSetMarkerLL(inst) != 0) {
                                CDispatcher_SendError2Router(inst->cdispatcher, s_081353a4);
                            }
                            dec->f40 = 0;
                        }
                        CDispatcher_SendError2Router(inst->cdispatcher, s_081353fc);
                    } else {
                        if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_08135450);
                        }
                        if (inst->shutdownRunning == 0 && inst->aborted == 0 && inst->f252 == 0) {
                            dec->f32 = in;
                            if (playerStartDecode(in, amx, dec) != 0) {
                                CDispatcher_SendError2Router(inst->cdispatcher, s_081354a0);
                                inst->job = 0;
                                if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_081354ec);
                                }
                            } else {
                                inst->job = dec->f4;
                                if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_081354ec);
                                }
                                if (StarRec_PAL_SemaWait(dec->fragmentSema) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_0813553c);
                                }
                                if (inst->job != 0) {
                                    if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_08135450);
                                    }
                                    inst->job = 0;
                                    if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_081354ec);
                                    }
                                }
                            }
                        } else {
                            if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                CDispatcher_SendError2Router(inst->cdispatcher, s_081354ec);
                            }
                            if (dec->f40 == 1) {
                                if (playerRemoveLastSetMarkerLL(inst) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_081353a4);
                                }
                                dec->f40 = 0;
                            }
                            StarRec_PAL_SemaWait(dec->aoWindowSema);
                            if (playerReleaseAmxBuffer(&amx, dec) != 0) {
                                CDispatcher_SendError2Router(inst->cdispatcher, s_0813558c);
                            }
                        }
                    }
                }
                ret = playerPlayerDecoderDeInit(&dec);
            }
        }
        if (empty == 1) {
            ret = 4;
            CDispatcher_SendError2Router(inst->cdispatcher, s_081355dc);
        } else if (found != 1) {
            ret = 4;
            CDispatcher_SendError2Router(inst->cdispatcher, s_08135634);
        }
    }
    return ret;
}

int playerStartVE(struct PlayVEParam *param, struct PromptInst *inst) __asm__("FUN_0806458c");

int playerStartVE(struct PlayVEParam *param, struct PromptInst *inst)
{
    char *fileName = 0;
    char *category = 0;
    const char *categoryName = 0;
    void *encoded = 0;
    int require = 1;
    int ret = 0;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 1;
    } else if (inst->shutdownMutex == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08134df4);
        ret = 1;
    } else if (inst->veRules == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08134e44);
        ret = 1;
    } else if (param == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08134e9c);
        ret = 1;
    } else if (param->category < 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08134ed0);
        ret = 1;
    } else if (param->number < 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08134f10);
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08134f4c);
        }
        if (inst->shutdownRunning != 1 && inst->f252 != 1 && inst->aborted != 1) {
            if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08134f84);
            }
            if (prompterGetPromptText(inst, param->category, &categoryName) < 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08134fc0);
                ret = 4;
            } else if (convertPRSTRING2GCFString((const unsigned short *)categoryName, &category) != 1) {
                ret = 4;
                CDispatcher_SendError2Router(inst->cdispatcher, s_08134ff8);
            } else {
                if (SSVERulePatternList_LookUp4IncompleteEncodedVEPrompt(inst->veRules, param->number, category, 1,
                                                                         &encoded) != 0) {
                    ret = 4;
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08135708);
                } else if (encoded == 0) {
                    if (SSVERulePatternList_GetFileName4Rule(inst->veRules, param->number, category, &fileName) != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_08135034);
                        ret = 4;
                    } else if (fileName == 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_08135080);
                        ret = 4;
                    } else if (SSVERulePatternList_RequireVEPrompt(inst->veRules, fileName, &require) != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_081350bc);
                        ret = 4;
                    } else if (require == 1) {
                        if (playerSendErrorMsg2Router(inst, s_08135108, fileName) != 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_08135130);
                        }
                        ret = 0;
                    } else {
                        ret = playerPlayFile(fileName, inst);
                        if (ret == 0) {
                        } else if (ret == 3) {
                            if (playerSendErrorMsg2Router(inst, s_08135164, fileName) != 0) {
                                CDispatcher_SendError2Router(inst->cdispatcher, s_0813518c);
                            }
                            if (inst->f180 == 1) {
                                dynstring_t *ds = 0;

                                if (dynstring_init(&ds) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_081351c0);
                                } else if (dynstring_append(ds, s_081344a8, fileName) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_081351f4);
                                }
                                CDispatcher_SendInfo2Router(inst->cdispatcher, ds->str);
                                if (ds != 0) {
                                    if (dynstring_deInit(&ds) != 0) {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_0813522c);
                                    }
                                }
                            }
                            ret = 0;
                            if (inst->f92 != 0) {
                                if (playerRemoveLastSetMarkerLL(inst) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_081348f0);
                                }
                                inst->f92 = 0;
                            }
                        } else {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_08135264);
                        }
                        require = 0;
                        if (SSVERulePatternList_RequireVEPrompt(inst->veRules, fileName, &require) != 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_08135298);
                            ret = 4;
                        }
                    }
                    if (fileName != 0) {
                        internStarRec_PAL_free(fileName);
                        fileName = 0;
                    }
                } else {
                    if (playerPlayIncompleteEncodedVEPrompt(encoded, inst) != 0) {
                        ret = 4;
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0813568c);
                    }
                    if (StarRec_IoSeek(encoded, 0, 0) != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_081356d4);
                    }
                    encoded = 0;
                    if (SSVERulePatternList_LookUp4IncompleteEncodedVEPrompt(inst->veRules, param->number, category, 0,
                                                                             &encoded) != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_08135708);
                    }
                }
                if (category != 0) {
                    internStarRec_PAL_free(category);
                    category = 0;
                }
            }
        } else {
            if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08134f84);
            }
            if (inst->f92 != 0) {
                if (playerRemoveLastSetMarkerLL(inst) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_081348f0);
                }
                inst->f92 = 0;
            }
        }
        if (ret != 0) {
            if (inst->f92 != 0) {
                if (playerRemoveLastSetMarkerLL(inst) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_081348f0);
                }
                inst->f92 = 0;
            }
        }
    }
    return ret;
}
