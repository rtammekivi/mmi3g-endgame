/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "daitemlist.h"

void internStarRec_PAL_free(void *p);

int DA_ItemList_FreeItem(struct DA_ListItem **p)
{
    if (p != 0) {
        if (*p != 0)
            internStarRec_PAL_free(*p);
        internStarRec_PAL_free(p);
    }
    return 1;
}
