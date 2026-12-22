/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

int SS_GetMemoPath(void *cdispatcher, const char *key, const char *def, char **path) __asm__("FUN_0806d624");
void SS_FreePath(char *path) __asm__("FUN_0806d7a0");
int prompterAddSubdir2Filename(struct PromptInst *inst, const char *name, char **path) __asm__("FUN_08053f4c");
int playerSendErrorMsg2Router(struct PromptInst *inst, const char *first, const char *second) __asm__("FUN_08061880");
int playerPlayFile(const char *filename, struct PromptInst *inst) __asm__("FUN_08063730");
int playerStartWait(int pause, struct PromptInst *inst) __asm__("FUN_080641f4");
extern const unsigned short s_0817f636[];
extern const unsigned short s_0817f642[];
extern const unsigned short s_0817f64e[];

union PlayParam {
    struct {
        int digits;
        int pause;
        unsigned short *string;
    } phone;
    unsigned short text[6];
};

int playerStartPhone(union PlayParam *param, struct PromptInst *inst) __asm__("FUN_08064be8");

extern char s_081343a0[], s_08134428[], s_0813444c[], s_081344a8[], s_08135760[], s_08135794[], s_081357d8[],
    s_0813582c[], s_08135870[], s_081358ac[], s_081358ec[], s_08135930[], s_08135970[], s_081359b0[], s_081359f0[],
    s_08135a28[], s_08135a4c[], s_08135a70[], s_08135a94[], s_08135ac8[];

int playerStartPhone(union PlayParam *param, struct PromptInst *inst)
{
    const unsigned short *token = 0;
    unsigned short *start;
    char *text = 0;
    char *path = 0;
    char *subPath = 0;
    char *subName = 0;
    int play = 0;
    int complete = 0;
    int stop = 0;
    int ret = 0;
    unsigned short digits[3] = {0, 0, 0};
    int count = 0;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 1;
    } else if (param == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08135760);
        ret = 1;
    } else {
        if (param->phone.string == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_08135794);
            ret = 1;
        } else if (inst->shutdownMutex == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_081357d8);
            ret = 1;
        } else if (param->phone.digits != 1 && param->phone.digits != 2) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_0813582c);
            ret = 1;
        } else {
            start = param->phone.string;
            while (*param->phone.string != 0 && !stop) {
                switch (*param->phone.string) {
                case '+':
                    token = s_0817f64e;
                    param->phone.string++;
                    play = 1;
                    break;
                case '*':
                    token = s_0817f642;
                    param->phone.string++;
                    play = 1;
                    break;
                case '#':
                    token = s_0817f636;
                    param->phone.string++;
                    play = 1;
                    break;
                default:
                    if (*param->phone.string >= '0' && *param->phone.string <= '9') {
                        while (*param->phone.string >= '0' && *param->phone.string <= '9' && !complete) {
                            digits[count] = *param->phone.string;
                            count++;
                            param->phone.string++;
                            if (count >= param->phone.digits || *param->phone.string == ' ' ||
                                *param->phone.string == 0) {
                                digits[count] = 0;
                                token = digits;
                                play = 1;
                                complete = 1;
                            }
                        }
                        complete = 0;
                    } else {
                        param->phone.string++;
                    }
                    break;
                }
                if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08135870);
                }
                if (inst->shutdownRunning == 1 || inst->f252 == 1 || inst->aborted == 1) {
                    if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_081358ac);
                    }
                    stop = 1;
                    if (inst->f92 != 0) {
                        if (playerRemoveLastSetMarkerLL(inst) != 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_081358ec);
                        }
                        inst->f92 = 0;
                    }
                } else {
                    if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_081358ac);
                    }
                    if (play == 1) {
                        count = 0;
                        if (convertPRSTRING2GCFString(token, &text) != 1) {
                            ret = 4;
                            CDispatcher_SendError2Router(inst->cdispatcher, s_08135930);
                            if (inst->f92 != 0) {
                                if (playerRemoveLastSetMarkerLL(inst) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_081358ec);
                                }
                                inst->f92 = 0;
                            }
                        } else {
                            if (prompterAddSubdir2Filename(inst, text, &subName) != 1) {
                                ret = 4;
                                CDispatcher_SendError2Router(inst->cdispatcher, s_08135970);
                                if (inst->f92 != 0) {
                                    if (playerRemoveLastSetMarkerLL(inst) != 0) {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_081358ec);
                                    }
                                    inst->f92 = 0;
                                }
                            } else if (SS_GetMemoPath(inst->cdispatcher, s_081343a0, subName, &subPath) != 1) {
                                ret = 4;
                                CDispatcher_SendError2Router(inst->cdispatcher, s_081359b0);
                                if (inst->f92 != 0) {
                                    if (playerRemoveLastSetMarkerLL(inst) != 0) {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_081358ec);
                                    }
                                    inst->f92 = 0;
                                }
                            } else if (SS_GetMemoPath(inst->cdispatcher, s_081343a0, text, &path) != 1) {
                                ret = 4;
                                CDispatcher_SendError2Router(inst->cdispatcher, s_081359f0);
                                if (inst->f92 != 0) {
                                    if (playerRemoveLastSetMarkerLL(inst) != 0) {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_081358ec);
                                    }
                                    inst->f92 = 0;
                                }
                            } else {
                                ret = playerPlayFile(subPath, inst);
                                if (ret == 3) {
                                    ret = playerPlayFile(path, inst);
                                    if (ret == 3) {
                                        if (playerSendErrorMsg2Router(inst, s_08134428, text) != 0) {
                                            CDispatcher_SendError2Router(inst->cdispatcher, s_0813444c);
                                        }
                                        if (inst->f180 == 1) {
                                            dynstring_t *ds = 0;

                                            if (dynstring_init(&ds) != 0) {
                                                CDispatcher_SendError2Router(inst->cdispatcher, s_08135a28);
                                            } else if (dynstring_append(ds, s_081344a8, text) != 0) {
                                                CDispatcher_SendError2Router(inst->cdispatcher, s_08135a4c);
                                            }
                                            CDispatcher_SendInfo2Router(inst->cdispatcher, ds->str);
                                            if (ds != 0) {
                                                if (dynstring_deInit(&ds) != 0) {
                                                    CDispatcher_SendError2Router(inst->cdispatcher, s_08135a70);
                                                }
                                            }
                                        }
                                        ret = 0;
                                        if (inst->f92 != 0) {
                                            if (playerRemoveLastSetMarkerLL(inst) != 0) {
                                                CDispatcher_SendError2Router(inst->cdispatcher, s_081358ec);
                                            }
                                            inst->f92 = 0;
                                        }
                                    }
                                }
                                if (ret != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_08135a94);
                                    if (inst->f92 != 0) {
                                        if (playerRemoveLastSetMarkerLL(inst) != 0) {
                                            CDispatcher_SendError2Router(inst->cdispatcher, s_081358ec);
                                        }
                                        inst->f92 = 0;
                                    }
                                }
                            }
                            SS_FreePath(path);
                            SS_FreePath(subPath);
                            if (text != 0) {
                                internStarRec_PAL_free(text);
                                text = 0;
                            }
                            if (subName != 0) {
                                internStarRec_PAL_free(subName);
                                subName = 0;
                            }
                        }
                        digits[0] = 0;
                        digits[1] = 0;
                        digits[2] = 0;
                        if (param->phone.pause > 0 && *param->phone.string != 0) {
                            if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
                                CDispatcher_SendError2Router(inst->cdispatcher, s_08135870);
                            }
                            if (inst->shutdownRunning != 1 && inst->f252 != 1 && inst->aborted != 1) {
                                if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_081358ac);
                                }
                                if (playerStartWait(param->phone.pause, inst) != 0) {
                                    ret = 4;
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_08135ac8);
                                }
                            } else {
                                stop = 1;
                                if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_081358ac);
                                }
                                if (inst->f92 != 0) {
                                    if (playerRemoveLastSetMarkerLL(inst) != 0) {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_081358ec);
                                    }
                                    inst->f92 = 0;
                                }
                            }
                        }
                        play = 0;
                    }
                }
            }
            param->phone.string = start;
        }
        if (param->phone.string != 0) {
            internStarRec_PAL_free(param->phone.string);
            param->phone.string = 0;
        }
    }
    return ret;
}
