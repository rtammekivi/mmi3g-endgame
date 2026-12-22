/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmdb.h"

int GdmDb_ReadCallTable(struct GdmDb *db, void *bs) __asm__("FUN_080e5abc");

static inline struct GdmCall *GdmDb_AddCall(struct GdmDb *db, int id)
{
    if (db == 0)
        return 0;
    if (id == -1)
        id = db->n_calls + 1;
    if (GdmDb_Reserve(&db->calls, &db->n_calls, id, 4) == 0)
        return 0;
    if (db->calls[id] != 0)
        return 0;
    if ((db->calls[id] = mempool_calloc(db->mem)) == 0)
        return 0;
    db->calls_used++;
    return db->calls[id];
}

static inline struct GdmName *GdmDb_AddField(struct GdmDb *db, struct GdmCall *call, const char *name, int value)
{
    int i;

    if (db == 0 || call == 0)
        return 0;
    i = call->fields_used++;
    if (GdmDb_Reserve(&call->fields, &call->n_fields, i, 4) == 0)
        return 0;
    if (call->fields[i] != 0)
        return 0;
    if ((call->fields[i] = mempool_calloc(db->mem)) == 0)
        return 0;
    call->fields[i]->value = value;
    if (name != 0) {
        call->fields[i]->name = stringpool_add(db->strings, name);
        if (call->fields[i]->name == 0)
            return 0;
    }
    return call->fields[i];
}

static inline struct GdmName *GdmDb_AddParam(struct GdmCall *call, struct GdmDb *db, const char *name, int value)
{
    int i;

    if (call == 0 || db == 0)
        return 0;
    i = call->params_used++;
    if (GdmDb_Reserve(&call->params, &call->n_params, i, 4) == 0)
        return 0;
    if (call->params[i] != 0)
        return 0;
    if ((call->params[i] = mempool_calloc(db->mem)) == 0)
        return 0;
    call->params[i]->value = value;
    if (name != 0) {
        call->params[i]->name = stringpool_add(db->strings, name);
        if (call->params[i]->name == 0)
            return 0;
    }
    return call->params[i];
}

int GdmDb_ReadCallTable(struct GdmDb *db, void *bs)
{
    int n = 0;
    int size = -1;
    int id;
    int count;
    int value;
    struct GdmCall *call;
    const char *text;

    if (db == 0 || bs == 0)
        return 2;
    if (db->separate == 1) {
        if (StarRec_BStrFindBlock(bs, 0x53595343, &size) != 0 || size < 0)
            return 3;
    } else {
        if (StarRec_BStrFindBlock(bs, 0x53444543, &size) != 0 || size < 0)
            return 3;
    }
    if (size == 0)
        return 15;
    if (StarRec_BStrReadInt32(bs, &n) != 0)
        return 18;
    if (n <= 0)
        return 15;
    while (n-- != 0) {
        if (StarRec_BStrReadInt32(bs, &id) != 0)
            return 18;
        if (id < 0)
            return 15;
        call = GdmDb_AddCall(db, id);
        if (call == 0)
            return 1;
        call->timeout = -1;
        if ((call->name = GdmDb_ReadString(db->strings, bs)) == 0)
            return 1;
        if (StarRec_BStrReadInt32(bs, &count) != 0)
            return 18;
        while (count-- != 0) {
            text = GdmDb_ReadString(db->strings, bs);
            if (StarRec_BStrReadInt32(bs, &value) != 0)
                return 18;
            if (text == 0)
                return 1;
            GdmDb_AddField(db, call, 0, value)->name = text;
        }
        if (StarRec_BStrReadInt32(bs, &count) != 0)
            return 18;
        while (count-- != 0) {
            text = GdmDb_ReadString(db->strings, bs);
            if (StarRec_BStrReadInt32(bs, &value) != 0)
                return 18;
            if (text == 0)
                return 1;
            GdmDb_AddParam(call, db, 0, value)->name = text;
        }
    }
    return 0;
}
