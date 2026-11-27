/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "daitemlist.h"

int DA_ItemList_RemoveId(void *list, int id) __asm__("FUN_080c0c2c");

int DA_ItemList_RemoveId(void *list, int id)
{
    int ret = 0;
    unsigned int n = 0;
    int v = 0;
    unsigned int i;

    if (list == 0)
        ret = 1;
    else if (id == 0)
        ret = 1;
    else if (DA_List_GetCount(list, &n) != 0)
        ret = 1;
    else
        for (i = 0; i < n; i++) {
            if (DA_List_Get(list, i, &v) != 0) {
                i = n;
                ret = 1;
            } else if (id == v) {
                if (DA_List_Remove(list, i) != 0)
                    ret = 1;
                i = n;
            }
        }
    return ret;
}
