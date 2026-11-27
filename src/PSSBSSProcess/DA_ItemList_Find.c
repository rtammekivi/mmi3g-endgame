/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "daitemlist.h"

int DA_ItemList_Find(void *list, int id, struct DA_ListItem **out) __asm__("FUN_080c0cbc");

int DA_ItemList_Find(void *list, int id, struct DA_ListItem **out)
{
    unsigned int n = 0;
    unsigned int i = 0;
    int ret = 1;
    struct DA_ListItem *it = 0;

    if (list != 0)
        if (out != 0)
            if (*out == 0)
                if (DA_List_GetCount(list, &n) == 0)
                    for (; i < n; i++) {
                        if (DA_List_Get(list, i, &it) != 0 || it == 0)
                            i = n;
                        else if (id == it->id) {
                            i = n;
                            ret = 0;
                            *out = it;
                        }
                    }
    return ret;
}
