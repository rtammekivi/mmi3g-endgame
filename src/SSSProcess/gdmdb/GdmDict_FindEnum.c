/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmdb.h"

int GdmDict_FindEnum(struct GdmDb *db, int id, const char *name) __asm__("FUN_08053868");

int GdmDict_FindEnum(struct GdmDb *db, int id, const char *name)
{
    int i = 0;

    if (db == 0 || name == 0)
        return -1;
    if (id >= 0 && id < db->n_vars && db->vars != 0 && db->vars[id] != 0 && db->vars[id]->enums != 0) {
        for (; i < db->vars[id]->n_enums; i++) {
            if (db->vars[id]->enums[i] != 0 && StarRec_PAL_strcmp(db->vars[id]->enums[i], name) == 0)
                return i;
        }
    }
    return -1;
}
