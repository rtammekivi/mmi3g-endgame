/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmdb.h"

int GdmDb_FindCall(struct GdmDb *db, const char *name) __asm__("FUN_080533a4");

int GdmDb_FindCall(struct GdmDb *db, const char *name)
{
    int i = 0;

    if (db == 0)
        return -1;
    if (db->calls != 0) {
        for (; i < db->n_calls; i++) {
            if (db->calls[i] != 0 && db->calls[i]->name != 0 && StarRec_PAL_strcmp(db->calls[i]->name, name) == 0)
                return i;
        }
    }
    return -1;
}
