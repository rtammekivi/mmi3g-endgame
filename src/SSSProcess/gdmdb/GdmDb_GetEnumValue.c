/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmdb.h"

int GdmDb_GetEnumValue(struct GdmDb *db, const char *name) __asm__("FUN_08053c80");

int GdmDb_GetEnumValue(struct GdmDb *db, const char *name)
{
    int i = 0;

    if (db == 0 || name == 0)
        return -1;
    if (db->enums != 0) {
        for (; i < db->n_enums; i++) {
            if (db->enums[i] != 0 && db->enums[i]->name != 0 && StarRec_PAL_strcmp(db->enums[i]->name, name) == 0)
                return db->enums[i]->value;
        }
    }
    return -1;
}
