/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmdb.h"

int GdmDb_ReadTypes(struct GdmDb *db, void *bs) __asm__("FUN_080e529c");

int GdmDb_ReadTypes(struct GdmDb *db, void *bs)
{
    int size = -1;
    int n;
    int id;
    int type;
    int k;
    int i;
    int j;

    if (db == 0 || bs == 0)
        return 2;
    if (StarRec_BStrFindBlock(bs, 0x54595045, &size) != 0 || size < 0)
        return 3;
    if (size == 0)
        return 9;
    if (StarRec_BStrReadInt32(bs, &n) != 0)
        return 18;
    if (n <= 0)
        return 9;
    if (GdmDb_Reserve(&db->vars, &db->n_vars, n, 4) == 0)
        return 1;
    for (i = 0; i < n; i++) {
        if (StarRec_BStrReadInt32(bs, &id) != 0)
            return 18;
        if (id < 0 || id >= n)
            return 9;
        if (db->vars[id] != 0)
            return 18;
        if ((db->vars[id] = mempool_calloc(db->mem)) == 0)
            return 1;
        if ((db->vars[id]->name = GdmDb_ReadString(db->strings, bs)) == 0)
            return 1;
        if (StarRec_BStrReadInt32(bs, &type) != 0)
            return 18;
        db->vars[id]->type = type;
        switch (type) {
        case 1:
        case 2:
        case 4:
        case 5:
        case 6:
        case 9:
        case 10:
        case 11:
            break;
        case 3:
            if (StarRec_BStrReadInt32(bs, &db->vars[id]->n_values) != 0)
                return 18;
            if (db->vars[id]->n_values < 0)
                return 9;
            if (GdmDb_Reserve(&db->vars[id]->enums, &db->vars[id]->n_enums, db->vars[id]->n_values, 4) == 0)
                return 1;
            for (j = 0; j < db->vars[id]->n_values; j++) {
                if (StarRec_BStrReadInt32(bs, &k) != 0)
                    return 18;
                if (GdmDb_Reserve(&db->vars[id]->enums, &db->vars[id]->n_enums, k, 4) == 0)
                    return 1;
                if ((db->vars[id]->enums[k] = GdmDb_ReadString(db->strings, bs)) == 0)
                    return 1;
            }
            break;
        case 8:
            if (StarRec_BStrReadInt32(bs, &db->vars[id]->entry) != 0)
                return 18;
            break;
        default:
            return 9;
        }
        db->vars_used++;
    }
    return 0;
}
