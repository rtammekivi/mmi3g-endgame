/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "daitemlist.h"

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");

int DA_ItemList_Add(void *list, int id, void *cb, void *ctx, struct DA_ListItem **out) __asm__("FUN_080c0d44");

int DA_ItemList_Add(void *list, int id, void *cb, void *ctx, struct DA_ListItem **out)
{
    int ret = 0;
    int fail;

    if (list == 0)
        ret = 1;
    else if (cb == 0)
        ret = 1;
    else {
        fail = 0;
        if (out == 0)
            fail = 1;
        else if (*out != 0)
            fail = 1;
        else if ((*out = internStarRec_PAL_malloc(16)) == 0)
            fail = 1;
        else {
            StarRec_PAL_memset(*out, 0, 16);
            (*out)->id = id;
            (*out)->cb = cb;
            (*out)->ctx = ctx;
        }
        if (fail == 1)
            ret = 1;
        else if (*out == 0)
            ret = 1;
        else if (DA_List_Add(list, *out, DA_ItemList_FreeItem) != 0)
            ret = 1;
    }
    return ret;
}
