/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "verulelist.h"

int SSVERulePatternList_Clear(struct VERulePatternList *handle)
{
    struct VERulePatternList *list = 0;

    if (handle == 0)
        return 1;
    list = handle;
    SSVERulePatternList_FreeList(list);
    list->head = 0;
    return 0;
}
