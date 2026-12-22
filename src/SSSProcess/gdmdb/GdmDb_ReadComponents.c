/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmdb.h"

int GdmDb_ReadComponents(struct GdmDb *db, void *bs) __asm__("FUN_080e5888");

static inline struct GdmList *GdmDb_AddAddr(struct GdmDb *db, int id)
{
    if (db == 0)
        return 0;
    if (GdmDb_Reserve(&db->addrs, &db->n_addrs, id, 4) == 0)
        return 0;
    if (db->addrs[id] != 0)
        return 0;
    if ((db->addrs[id] = mempool_calloc(db->mem)) == 0)
        return 0;
    db->addrs_used++;
    return db->addrs[id];
}

static inline struct GdmList *GdmDb_AddName(struct GdmDb *db, int id)
{
    if (db == 0)
        return 0;
    if (GdmDb_Reserve(&db->names, &db->n_names, id, 4) == 0)
        return 0;
    if (db->names[id] != 0)
        return 0;
    if ((db->names[id] = mempool_calloc(db->mem)) == 0)
        return 0;
    db->names_used++;
    return db->names[id];
}

int GdmDb_ReadComponents(struct GdmDb *db, void *bs)
{
    int size = -1;
    int n;
    int id;
    int count;
    int i;
    int j;
    struct GdmList *list;
    struct GdmName *item;

    if (db == 0 || bs == 0)
        return 2;
    if (StarRec_BStrFindBlock(bs, 0x434e5054, &size) != 0 || size < 0)
        return 3;
    if (size == 0)
        return 12;
    if (StarRec_BStrReadInt32(bs, &n) != 0)
        return 18;
    if (n < 0)
        return 12;
    for (i = 0; i < n; i++) {
        if (StarRec_BStrReadInt32(bs, &id) != 0)
            return 18;
        list = GdmDb_AddAddr(db, id);
        if (list == 0)
            return 1;
        if ((list->name = GdmDb_ReadString(db->strings, bs)) == 0)
            return 1;
        if (StarRec_BStrReadInt32(bs, &count) != 0)
            return 18;
        for (j = 0; j < count; j++) {
            item = GdmDb_AddItem(db, list, 0, 0);
            if (item == 0)
                return 1;
            if ((item->name = GdmDb_ReadString(db->strings, bs)) == 0)
                return 1;
            if (StarRec_BStrReadInt32(bs, &item->value) != 0)
                return 18;
        }
    }
    if (StarRec_BStrReadInt32(bs, &n) != 0)
        return 18;
    if (n < 0)
        return 12;
    for (i = 0; i < n; i++) {
        if (StarRec_BStrReadInt32(bs, &id) != 0)
            return 18;
        list = GdmDb_AddName(db, id);
        if (list == 0)
            return 1;
        if ((list->name = GdmDb_ReadString(db->strings, bs)) == 0)
            return 1;
        if (StarRec_BStrReadInt32(bs, &count) != 0)
            return 18;
        for (j = 0; j < count; j++) {
            item = GdmDb_AddItem(db, list, 0, 0);
            if ((item->name = GdmDb_ReadString(db->strings, bs)) == 0)
                return 1;
            if (StarRec_BStrReadInt32(bs, &item->value) != 0)
                return 18;
        }
    }
    return 0;
}
