/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmdb.h"

int GdmDict_GetEntry(struct GdmDb *db, const int id) __asm__("FUN_08053b08");

int GdmDict_GetEntry(struct GdmDb *db, const int id)
{
    int ret = -1;

    if (db == 0)
        return ret;
    if (id >= 0)
        if (id < db->n_vars)
            if (db->vars != 0) {
                struct GdmVar *v = db->vars[id];
                if (v == 0)
                    return -1;
                if (v->type == 8)
                    return v->entry;
                else
                    ret = -1;
            }
    return ret;
}
