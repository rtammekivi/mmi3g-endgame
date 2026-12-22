/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

int SS_GetMemoPath(void *cdispatcher, const char *key, const char *def, char **path) __asm__("FUN_0806d624");
void SS_FreePath(char *path) __asm__("FUN_0806d7a0");
int prompterAddSubdir2Filename(struct PromptInst *inst, const char *name, char **path) __asm__("FUN_08053f4c");
int playerSendErrorMsg2Router(struct PromptInst *inst, const char *first, const char *second) __asm__("FUN_08061880");
int playerPlayFile(const char *filename, struct PromptInst *inst) __asm__("FUN_08063730");
int itostr(int value, char **out);

struct PlayValueParam {
    int value;
};

int playerStartValue(struct PlayValueParam *param, struct PromptInst *inst) __asm__("FUN_08063b50");

extern char s_081341ec[], s_08134240[], s_08134274[], s_081342b8[], s_081342f4[], s_08134334[], s_08134360[],
    s_081343a0[], s_081343b0[], s_081343f0[], s_08134428[], s_0813444c[], s_08134470[], s_081344a8[], s_081344c8[],
    s_08134500[], s_08134538[], s_0813457c[];

int playerStartValue(struct PlayValueParam *param, struct PromptInst *inst)
{
    char *text = 0;
    char *path = 0;
    char *subPath = 0;
    char *subName = 0;
    int ret = 0;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 1;
    } else if (inst->shutdownMutex == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_081341ec);
        ret = 1;
    } else if (param == 0) {
        ret = 1;
        CDispatcher_SendError2Router(inst->cdispatcher, s_08134240);
    } else if (param->value < 0) {
        ret = 1;
        CDispatcher_SendError2Router(inst->cdispatcher, s_08134274);
    } else {
        if (StarRec_PAL_MutexWait(inst->shutdownMutex) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_081342b8);
        }
        if (inst->shutdownRunning != 1 && inst->f252 != 1 && inst->aborted != 1) {
            if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_081342f4);
            }
            if (itostr(param->value, &text) != 1) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_08134334);
                ret = 4;
            } else {
                if (prompterAddSubdir2Filename(inst, text, &subName) != 1) {
                    ret = 4;
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08134360);
                } else if (SS_GetMemoPath(inst->cdispatcher, s_081343a0, subName, &subPath) != 1) {
                    ret = 4;
                    CDispatcher_SendError2Router(inst->cdispatcher, s_081343b0);
                } else if (SS_GetMemoPath(inst->cdispatcher, s_081343a0, text, &path) != 1) {
                    ret = 4;
                    CDispatcher_SendError2Router(inst->cdispatcher, s_081343f0);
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
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_08134470);
                                } else if (dynstring_append(ds, s_081344a8, text) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_081344c8);
                                }
                                CDispatcher_SendInfo2Router(inst->cdispatcher, ds->str);
                                if (ds != 0) {
                                    if (dynstring_deInit(&ds) != 0) {
                                        CDispatcher_SendError2Router(inst->cdispatcher, s_08134500);
                                    }
                                }
                            }
                            ret = 0;
                            if (inst->f92 != 0) {
                                if (playerRemoveLastSetMarkerLL(inst) != 0) {
                                    CDispatcher_SendError2Router(inst->cdispatcher, s_08134538);
                                }
                                inst->f92 = 0;
                            }
                        }
                    }
                    if (ret != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0813457c);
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
        } else {
            if (StarRec_PAL_MutexSignal(inst->shutdownMutex) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_081342f4);
            }
            if (inst->f92 != 0) {
                if (playerRemoveLastSetMarkerLL(inst) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08134538);
                }
                inst->f92 = 0;
            }
        }
        if (ret != 0) {
            if (inst->f92 != 0) {
                if (playerRemoveLastSetMarkerLL(inst) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_08134538);
                }
                inst->f92 = 0;
            }
        }
    }
    return ret;
}
