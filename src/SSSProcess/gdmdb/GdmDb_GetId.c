/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmdb.h"

int GdmDb_GetId(struct GdmDb *db, const char *name, int *id) __asm__("FUN_08053d00");

int GdmDb_GetId(struct GdmDb *db, const char *name, int *id)
{
    int i = 0;

    if (db == 0 || name == 0 || id == 0)
        return 0;
    if (db->ids != 0) {
        for (; i < db->n_ids; i++) {
            if (db->ids[i] != 0 && db->ids[i]->name != 0 && StarRec_PAL_strcmp(db->ids[i]->name, name) == 0) {
                *id = db->ids[i]->value;
                return 1;
            }
        }
    }
    return 0;
}
