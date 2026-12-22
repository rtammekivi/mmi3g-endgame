/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "verulelist.h"

extern char s_081420a0[], s_081420ec[], s_08142140[], s_0814218c[], s_081421d8[], s_08142228[];

char *SSVERulePatternList_GetPatternfile4VERule(struct VERulePatternList *handle, const char *rulename)
{
    struct VERulePatternList *list;
    struct VERulePattern *p;

    if (handle == 0)
        return 0;
    list = handle;
    if (rulename == 0) {
        CDispatcher_SendError2Router(list->cdispatcher, s_081420a0);
        return 0;
    }
    if (list->mutex == 0) {
        CDispatcher_SendError2Router(list->cdispatcher, s_081420ec);
        return 0;
    }
    p = list->head;
    if (p == 0)
        return 0;
    if (StarRec_PAL_MutexWait(list->mutex) != 0) {
        CDispatcher_SendError2Router(list->cdispatcher, s_08142140);
        return 0;
    }
    for (;;) {
        if (p->rulename == 0) {
            if (StarRec_PAL_MutexSignal(list->mutex) != 0) {
                CDispatcher_SendError2Router(list->cdispatcher, s_0814218c);
            }
            CDispatcher_SendError2Router(list->cdispatcher, s_081421d8);
            return 0;
        }
        if (StarRec_PAL_strcmp(p->rulename, rulename) == 0) {
            if (p->patternfile == 0) {
                if (StarRec_PAL_MutexSignal(list->mutex) != 0) {
                    CDispatcher_SendError2Router(list->cdispatcher, s_0814218c);
                }
                CDispatcher_SendError2Router(list->cdispatcher, s_08142228);
                return 0;
            }
            if (StarRec_PAL_MutexSignal(list->mutex) != 0) {
                CDispatcher_SendError2Router(list->cdispatcher, s_0814218c);
            }
            return p->patternfile;
        }
        if (p->next == 0) {
            if (StarRec_PAL_MutexSignal(list->mutex) != 0) {
                CDispatcher_SendError2Router(list->cdispatcher, s_0814218c);
            }
            return 0;
        }
        p = p->next;
    }
}
