/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmdb.h"

const char *GdmDb_GetEnumName(struct GdmDb *db, int value) __asm__("FUN_08053c30");

const char *GdmDb_GetEnumName(struct GdmDb *db, int value)
{
    int i = 0;

    if (db == 0)
        return 0;
    if (value >= 0 && db->enums != 0) {
        for (; i < db->n_enums; i++) {
            if (db->enums[i] != 0 && db->enums[i]->value == value)
                return db->enums[i]->name;
        }
    }
    return 0;
}
