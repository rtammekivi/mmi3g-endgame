/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "verulelist.h"

extern char s_081432a8[], s_08143300[], s_08143358[], s_081433b0[], s_08143404[], s_08143454[], s_081434a8[],
    s_081434fc[], s_08143564[], s_081435b8[];

int StarRec_IoPtrGet(void *io, void **ptr);
int StarRec_IoMemClose(void **io);

int SSVERulePatternList_SetIncompleteEncodedVEPrompt(struct VERulePatternList *handle, const char *name, void **data)
{
    struct VERulePatternList *list = 0;
    void *buf = 0;
    int ret = 0;

    if (handle == 0) {
        ret = 1;
    } else {
        list = handle;
        if (list->cdispatcher == 0) {
            ret = 1;
        } else if (name == 0 && data != 0) {
            CDispatcher_SendError2Router(list->cdispatcher, s_081432a8);
            ret = 1;
        } else if (data == 0 && name != 0) {
            CDispatcher_SendError2Router(list->cdispatcher, s_08143300);
            ret = 1;
        } else if (data != 0 && *data == 0) {
            CDispatcher_SendError2Router(list->cdispatcher, s_08143358);
            ret = 1;
        }
        if (ret != 1) {
            if (StarRec_PAL_MutexWait(list->promptMutex) != 0) {
                CDispatcher_SendError2Router(list->cdispatcher, s_081433b0);
            }
            if (list->promptLocked == 1) {
                ret = 1;
            } else if (data == 0 && name == 0) {
                if (list->promptData != 0) {
                    if (StarRec_IoPtrGet(list->promptData, &buf) != 0) {
                        CDispatcher_SendError2Router(list->cdispatcher, s_08143404);
                        ret = 1;
                    } else {
                        if (buf != 0) {
                            internStarRec_PAL_free(buf);
                            buf = 0;
                        }
                        if (StarRec_IoMemClose(&list->promptData) != 0) {
                            CDispatcher_SendError2Router(list->cdispatcher, s_08143454);
                            ret = 1;
                        }
                        if (list->promptName != 0) {
                            internStarRec_PAL_free(list->promptName);
                            list->promptName = 0;
                        }
                    }
                }
            } else {
                if (list->promptData != 0 || list->promptName != 0) {
                    CDispatcher_SendError2Router(list->cdispatcher, s_081434a8);
                    ret = 1;
                } else {
                    list->promptName = internStarRec_PAL_malloc(StarRec_PAL_strlen(name) + 1);
                    if (list->promptName == 0) {
                        CDispatcher_SendError2Router(list->cdispatcher, s_081434fc);
                        ret = 1;
                    } else if (StarRec_PAL_strcpy(list->promptName, name) == 0) {
                        CDispatcher_SendError2Router(list->cdispatcher, s_08143564);
                        ret = 1;
                        if (list->promptName != 0) {
                            internStarRec_PAL_free(list->promptName);
                            list->promptName = 0;
                        }
                    } else {
                        if (data != 0) {
                            list->promptData = *data;
                            *data = 0;
                        }
                    }
                }
            }
            if (StarRec_PAL_MutexSignal(list->promptMutex) != 0) {
                CDispatcher_SendError2Router(list->cdispatcher, s_081435b8);
            }
        }
    }
    return ret;
}
