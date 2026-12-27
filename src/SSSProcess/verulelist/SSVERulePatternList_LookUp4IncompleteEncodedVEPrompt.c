/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "verulelist.h"

int itostr(int value, char **str);

extern char s_081429b8[], s_08142c0c[], s_08142cf8[], s_08142d78[], s_08142dd0[], s_08142e28[], s_08142e80[],
    s_08142ed8[], s_08142f30[], s_08142f84[], s_08142fdc[], s_08143034[], s_08143094[], s_081430e0[], s_08143138[],
    s_081431a4[], s_081431fc[], s_0814324c[];

int SSVERulePatternList_LookUp4IncompleteEncodedVEPrompt(struct VERulePatternList *handle, int number,
                                                         const char *rulename, int lock,
                                                         void **data) __asm__("FUN_080706d4");

int SSVERulePatternList_LookUp4IncompleteEncodedVEPrompt(struct VERulePatternList *handle, int number,
                                                         const char *rulename, int lock, void **data)
{
    struct VERulePatternList *list = 0;
    char *numStr = 0;
    char *buf = 0;
    char *prefixed = 0;
    int ret = 0;
    unsigned int len = 0;
    unsigned int dot = 0;
    unsigned int extLen = 0;
    unsigned int baseLen = 0;

    if (handle == 0) {
        ret = 1;
    } else {
        list = handle;
        if (list->cdispatcher == 0) {
            ret = 1;
        } else if (list->promptMutex == 0) {
            CDispatcher_SendError2Router(list->cdispatcher, s_08142cf8);
            ret = 1;
        } else if (rulename == 0) {
            CDispatcher_SendError2Router(list->cdispatcher, s_08142d78);
            ret = 1;
        } else if (number < 0) {
            CDispatcher_SendError2Router(list->cdispatcher, s_08142dd0);
            ret = 1;
        } else if (data == 0) {
            CDispatcher_SendError2Router(list->cdispatcher, s_08142e28);
            ret = 1;
        } else if (*data != 0) {
            CDispatcher_SendError2Router(list->cdispatcher, s_08142e80);
            ret = 1;
        } else {
            if (StarRec_PAL_MutexWait(list->promptMutex) != 0)
                CDispatcher_SendError2Router(list->cdispatcher, s_08142ed8);
            if (lock == 0) {
                list->promptLocked = 0;
            } else if (list->promptName != 0) {
                struct VERulePatternList *owner = list;
                const char *name = rulename;

                if (owner == 0)
                    ret = 1;
                else if (name == 0)
                    ret = 1;
                else if (StarRec_PAL_strncmp(name, s_081429b8, 7) != 0) {
                    prefixed = internStarRec_PAL_malloc(StarRec_PAL_strlen(name) + 8);
                    if (prefixed == 0) {
                        CDispatcher_SendError2Router(owner->cdispatcher, s_08142f30);
                        ret = 1;
                    } else if (StarRec_PAL_strcpy(prefixed, s_081429b8) == 0) {
                        CDispatcher_SendError2Router(list->cdispatcher, s_08142f84);
                        ret = 1;
                    } else if (StarRec_PAL_strcat(prefixed, rulename) == 0) {
                        CDispatcher_SendError2Router(list->cdispatcher, s_08142fdc);
                        ret = 1;
                    } else {
                        rulename = prefixed;
                    }
                }
                if (ret != 1) {
                    rulename = SSVERulePatternList_GetPatternfile4VERule(list, rulename);
                    if (rulename == 0) {
                        CDispatcher_SendError2Router(list->cdispatcher, s_08143034);
                        ret = 1;
                    } else {
                        len = StarRec_PAL_strlen(rulename);
                        dot = len - 1;
                        while (rulename[dot] != '.' && dot != 0)
                            dot--;
                        if (dot != 0)
                            extLen = len - dot;
                        else
                            extLen = 0;
                        baseLen = len - extLen;
                        if (itostr(number, &numStr) != 1) {
                            CDispatcher_SendError2Router(list->cdispatcher, s_08143094);
                            ret = 1;
                        } else if (numStr == 0) {
                            CDispatcher_SendError2Router(list->cdispatcher, s_081430e0);
                            ret = 1;
                        } else if ((buf = internStarRec_PAL_malloc((baseLen += StarRec_PAL_strlen(numStr)) + 2)) == 0) {
                            CDispatcher_SendError2Router(list->cdispatcher, s_08143138);
                            ret = 1;
                        } else if (StarRec_PAL_strncpy(buf, rulename, len - extLen) == 0) {
                            CDispatcher_SendError2Router(list->cdispatcher, s_081431a4);
                            ret = 1;
                        } else {
                            buf[len - extLen] = 0;
                            if (StarRec_PAL_strcat(buf, s_08142c0c) == 0 || StarRec_PAL_strcat(buf, numStr) == 0) {
                                CDispatcher_SendError2Router(list->cdispatcher, s_08142fdc);
                                ret = 1;
                            } else if (StarRec_PAL_strcmp(buf, list->promptName) == 0) {
                                if (list->promptData != 0) {
                                    *data = list->promptData;
                                    list->promptLocked = lock;
                                } else {
                                    CDispatcher_SendError2Router(list->cdispatcher, s_081431fc);
                                    ret = 1;
                                }
                            }
                        }
                        if (numStr != 0) {
                            internStarRec_PAL_free(numStr);
                            numStr = 0;
                        }
                        if (buf != 0)
                            internStarRec_PAL_free(buf);
                    }
                }
                if (prefixed != 0)
                    internStarRec_PAL_free(prefixed);
            }
            if (StarRec_PAL_MutexSignal(list->promptMutex) != 0)
                CDispatcher_SendError2Router(list->cdispatcher, s_0814324c);
        }
    }
    return ret;
}
