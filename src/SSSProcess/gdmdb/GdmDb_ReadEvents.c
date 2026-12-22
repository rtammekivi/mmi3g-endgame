/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmdb.h"

int GdmDb_ReadEvents(struct GdmDb *db, void *bs) __asm__("FUN_080e5484");

static inline const char **GdmDb_AddEvent(struct GdmDb *db, int id)
{
    if (db == 0)
        return 0;
    if (id == -1)
        id = db->n_events + 1;
    if (GdmDb_Reserve(&db->events, &db->n_events, id, 4) == 0)
        return 0;
    db->events_used++;
    return &db->events[id];
}

int GdmDb_ReadEvents(struct GdmDb *db, void *bs)
{
    int size = -1;
    int n;
    int id;
    const char **event;

    if (db == 0 || bs == 0)
        return 2;
    if (StarRec_BStrFindBlock(bs, 0x45564e54, &size) != 0 || size < 0)
        return 3;
    if (size == 0)
        return 10;
    if (StarRec_BStrReadInt32(bs, &n) != 0)
        return 18;
    if (n < 0)
        return 10;
    while (n-- != 0) {
        if (StarRec_BStrReadInt32(bs, &id) != 0)
            return 18;
        if (id < 0)
            return 10;
        event = GdmDb_AddEvent(db, id);
        if (event == 0)
            return 1;
        if ((*event = GdmDb_ReadString(db->strings, bs)) == 0)
            return 1;
    }
    return 0;
}
