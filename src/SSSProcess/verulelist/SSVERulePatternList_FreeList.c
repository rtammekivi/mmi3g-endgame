/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "verulelist.h"

void SSVERulePatternList_FreeList(struct VERulePatternList *list)
{
    if (list != 0 && list->mutex != 0) {
        StarRec_PAL_MutexWait(list->mutex);
        while (list->head != 0) {
            struct VERulePattern *node = list->head;

            list->head = node->next;
            internStarRec_PAL_free(node->patternfile);
            node->patternfile = 0;
            internStarRec_PAL_free(node->rulename);
            node->rulename = 0;
            internStarRec_PAL_free(node);
        }
        if (StarRec_PAL_MutexSignal(list->mutex) != 0) {
        }
    }
}
