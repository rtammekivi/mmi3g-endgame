/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

int SS_GetMemoPath(void *cdispatcher, const char *key, const char *def, char **path) __asm__("FUN_0806d624");
void SS_FreePath(char *path) __asm__("FUN_0806d7a0");
int prompterAddSubdir2Filename(struct PromptInst *inst, const char *name, char **path) __asm__("FUN_08053f4c");
int playerSendErrorMsg2Router(struct PromptInst *inst, const char *first, const char *second) __asm__("FUN_08061880");
int playerPlayFile(const char *filename, struct PromptInst *inst) __asm__("FUN_08063730");

struct PlayFileParam {
    const unsigned short *fileName;
};

int playerStartFile(struct PlayFileParam *param, struct PromptInst *inst) __asm__("FUN_08063e48");

extern char s_081343a0[], s_08134428[], s_0813444c[], s_081344a8[], s_081345b0[], s_08134604[], s_08134638[],
    s_0813467c[], s_081346b8[], s_081346f4[], s_08134734[], s_08134770[], s_08134784[], s_081347bc[], s_081347fc[],
    s_08134810[], s_08134848[], s_08134880[], s_081348b8[], s_081348f0[], s_08134930[], s_08134964[];

int playerStartFile(struct PlayFileParam *param, struct PromptInst *inst)
{
    char *text = 0;
    char *subPath = 0;
    char *path = 0;
    char *vePath = 0;
    char *recogPath = 0;
    char *subName = 0;
    int ret = 0;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 1;
    } else if (inst->shutdownMutex == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_081345b0);
        ret = 1;
    } else if (param == 0) {
        ret = 1;
        CDispatcher_SendError2Router(inst->cdispatcher, s_08134604);
    } else if (param->fileName == 0) {
        ret = 1;
        CDispatcher_SendError2Router(inst->cdispatcher, s_08134638);
    } else {
        if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_0813467c);
        }
        if (inst->shutdownRunning != 1 && inst->f252 != 1 && inst->aborted != 1) {
            if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_081346b8);
            }
            if (convertPRSTRING2GCFString(param->fileName, &text) != 1) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_081346f4);
                ret = 4;
            } else {
                if (prompterAddSubdir2Filename(inst, text, &subName) != 1) {
                    ret = 4;
                    CDispatcher_SendError2Router(inst->cdispatcher, s_081347bc);
                } else if (SS_GetMemoPath(inst->cdispatcher, s_081343a0, subName, &subPath) != 1) {
                    ret = 4;
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08134734);
                } else {
                    ret = playerPlayFile(subPath, inst);
                    if (ret == 0) {
                    } else if (ret == 3) {
                        if (subName != 0) {
                            internStarRec_PAL_free(subName);
                            subName = 0;
                        }
                        if (SS_GetMemoPath(inst->cdispatcher, s_081343a0, text, &path) != 1) {
                            ret = 4;
                            CDispatcher_SendError2Router(inst->cdispatcher, s_08134734);
                        } else {
                            ret = playerPlayFile(path, inst);
                            if (ret == 0) {
                            } else if (ret == 3) {
                                if (prompterAddSubdir2Filename(inst, text, &subName) != 1) {
                                    ret = 4;
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_081347bc);
                                } else if (SS_GetMemoPath(inst->cdispatcher, s_08134770, subName, &vePath) != 1) {
                                    ret = 4;
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_08134784);
                                } else {
                                    ret = playerPlayFile(vePath, inst);
                                    if (ret == 0) {
                                    } else if (ret == 3) {
                                        if (subName != 0) {
                                            internStarRec_PAL_free(subName);
                                            subName = 0;
                                        }
                                        if (prompterAddSubdir2Filename(inst, text, &subName) != 1) {
                                            ret = 4;
                                            CDispatcher_SendError2Router(inst->cdispatcher, s_081347bc);
                                        } else if (SS_GetMemoPath(inst->cdispatcher, s_081347fc, subName,
                                                                  &recogPath) != 1) {
                                            ret = 4;
                                            CDispatcher_SendError2Router(inst->cdispatcher, s_08134810);
                                        } else {
                                            ret = playerPlayFile(recogPath, inst);
                                            if (ret == 0) {
                                            } else if (ret == 3) {
                                                if (playerSendErrorMsg2Router(inst, s_08134428, text) != 0) {
                                                    CDispatcher_SendError2Router(inst->cdispatcher, s_0813444c);
                                                }
                                                if (inst->f180 == 1) {
                                                    dynstring_t *ds = 0;

                                                    if (dynstring_init(&ds) != 0) {
                                                        CDispatcher_SendError2Router(inst->cdispatcher, s_08134848);
                                                    } else if (dynstring_append(ds, s_081344a8, text) != 0) {
                                                        CDispatcher_SendError2Router(inst->cdispatcher, s_08134880);
                                                    }
                                                    CDispatcher_SendInfo2Router(inst->cdispatcher, ds->str);
                                                    if (ds != 0) {
                                                        if (dynstring_deInit(&ds) != 0) {
                                                            CDispatcher_SendError2Router(inst->cdispatcher, s_081348b8);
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
                                                CDispatcher_SendError2Router(inst->cdispatcher, s_08134930);
                                            }
                                        }
                                    } else {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_08134930);
                                    }
                                }
                            } else {
                                CDispatcher_SendError2Router(inst->cdispatcher, s_08134930);
                            }
                        }
                    } else {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_08134930);
                    }
                }
                SS_FreePath(subPath);
                SS_FreePath(path);
                SS_FreePath(vePath);
                SS_FreePath(recogPath);
                if (text != 0) {
                    internStarRec_PAL_free(text);
                    text = 0;
                }
                if (subName != 0) {
                    internStarRec_PAL_free(subName);
                    subName = 0;
                }
            }
        } else {
            if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_081346b8);
            }
            if (inst->f92 != 0) {
                if (playerRemoveLastSetMarkerLL(inst) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08134964);
                }
                inst->f92 = 0;
            }
        }
        if (ret != 0) {
            if (inst->f92 != 0) {
                if (playerRemoveLastSetMarkerLL(inst) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08134964);
                }
                inst->f92 = 0;
            }
        }
    }
    return ret;
}
