/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "verulelist.h"

int StarRec_PAL_MutexDeInit(void **m);

int SSVERulePatternList_DeInit(struct VERulePatternList **handle)
{
    struct VERulePatternList *list = 0;

    if (handle == 0 || *handle == 0)
        return 1;
    list = *handle;
    SSVERulePatternList_SetIncompleteEncodedVEPrompt(list, 0, 0);
    list->cdispatcher = 0;
    if (list->head != 0) {
        SSVERulePatternList_FreeList(list);
        list->head = 0;
    }
    if (list->mutex != 0)
        StarRec_PAL_MutexDeInit(&list->mutex);
    if (list->promptMutex != 0)
        StarRec_PAL_MutexDeInit(&list->promptMutex);
    list->requiredPrompt = 0;
    if (list->requireMutex != 0)
        StarRec_PAL_MutexDeInit(&list->requireMutex);
    internStarRec_PAL_free(list);
    *handle = 0;
    return 0;
}
