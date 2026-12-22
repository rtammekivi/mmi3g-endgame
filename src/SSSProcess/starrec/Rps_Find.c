/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "starrec.h"

struct RpsItem *Rps_Find(struct Rps *rps, const char *name, int id)
{
    struct RpsItem *found = 0;
    struct RpsItem *item;
    int hasName = Rps_SameName(name, name);
    int hasId = Rps_IsId(id);
    int i;

    for (i = 0; i < rps->count; i++) {
        item = &rps->items[i];
        if ((hasId && item->id == id) || (hasName && Rps_SameName(item->name, name))) {
            found = item;
            break;
        }
    }
    return found;
}
