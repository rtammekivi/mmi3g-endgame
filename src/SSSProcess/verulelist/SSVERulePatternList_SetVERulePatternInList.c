/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "verulelist.h"

extern char s_0814246c[], s_081424b8[], s_08142508[], s_08142560[], s_081425ac[], s_081425fc[], s_08142650[],
    s_081426a4[], s_081426f0[];

int SSVERulePatternList_SetVERulePatternInList(struct VERulePatternList *handle, const char *rulename,
                                               const char *patternfile)
{
    struct VERulePatternList *list;
    struct VERulePattern *p;

    if (handle == 0)
        return 1;
    list = handle;
    if (rulename == 0) {
        CDispatcher_SendError2Router(list->cdispatcher, s_0814246c);
        return 1;
    }
    if (patternfile == 0) {
        CDispatcher_SendError2Router(list->cdispatcher, s_081424b8);
        return 1;
    }
    if (list->mutex == 0) {
        CDispatcher_SendError2Router(list->cdispatcher, s_08142508);
        return 1;
    }
    if (StarRec_PAL_MutexWait(list->mutex) != 0) {
        CDispatcher_SendError2Router(list->cdispatcher, s_08142560);
        return 1;
    }
    if (list->head == 0) {
        list->head = CreateVERulePatternListElement(list, rulename, patternfile);
        if (StarRec_PAL_MutexSignal(list->mutex) != 0) {
            CDispatcher_SendError2Router(list->cdispatcher, s_081425ac);
        }
        return 0;
    }
    p = list->head;
    for (;;) {
        if (p->rulename == 0) {
            if (StarRec_PAL_MutexSignal(list->mutex) != 0) {
                CDispatcher_SendError2Router(list->cdispatcher, s_081425ac);
            }
            CDispatcher_SendError2Router(list->cdispatcher, s_081425fc);
            return 1;
        }
        if (StarRec_PAL_strcmp(p->rulename, rulename) == 0) {
            if (p->patternfile == 0) {
                if (StarRec_PAL_MutexSignal(list->mutex) != 0) {
                    CDispatcher_SendError2Router(list->cdispatcher, s_081425ac);
                }
                CDispatcher_SendError2Router(list->cdispatcher, s_08142650);
                return 1;
            }
            if (StarRec_PAL_strcmp(p->patternfile, patternfile) == 0) {
                if (StarRec_PAL_MutexSignal(list->mutex) != 0) {
                    CDispatcher_SendError2Router(list->cdispatcher, s_081425ac);
                }
                return 1;
            }
            internStarRec_PAL_free(p->patternfile);
            p->patternfile = internStarRec_PAL_malloc(StarRec_PAL_strlen(patternfile) + 1);
            if (p->patternfile == 0) {
                if (StarRec_PAL_MutexSignal(list->mutex) != 0) {
                    CDispatcher_SendError2Router(list->cdispatcher, s_081425ac);
                }
                CDispatcher_SendError2Router(list->cdispatcher, s_081426a4);
                return 1;
            }
            if (StarRec_PAL_strcpy(p->patternfile, patternfile) == 0) {
                if (StarRec_PAL_MutexSignal(list->mutex) != 0) {
                    CDispatcher_SendError2Router(list->cdispatcher, s_081425ac);
                }
                CDispatcher_SendError2Router(list->cdispatcher, s_081426f0);
                return 1;
            }
            if (StarRec_PAL_MutexSignal(list->mutex) != 0) {
                CDispatcher_SendError2Router(list->cdispatcher, s_081425ac);
            }
            return 0;
        }
        if (p->next == 0) {
            p->next = CreateVERulePatternListElement(list, rulename, patternfile);
            if (StarRec_PAL_MutexSignal(list->mutex) != 0) {
                CDispatcher_SendError2Router(list->cdispatcher, s_081425ac);
            }
            return 0;
        }
        p = p->next;
    }
}
