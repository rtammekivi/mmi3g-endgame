/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmdb.h"

struct GdmName *GdmDb_AddItem(struct GdmDb *db, struct GdmList *list, const char *name, int value)
{
    int i;

    if (db == 0 || list == 0)
        return 0;
    i = list->used++;
    if (GdmDb_Reserve(&list->items, &list->n, i, 4) == 0)
        return 0;
    if (list->items[i] != 0)
        return 0;
    if ((list->items[i] = mempool_calloc(db->mem)) == 0)
        return 0;
    list->items[i]->value = value;
    if (name != 0) {
        list->items[i]->name = stringpool_add(db->strings, name);
        if (list->items[i]->name == 0)
            return 0;
    }
    return list->items[i];
}
