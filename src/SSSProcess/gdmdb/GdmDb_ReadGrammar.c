/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmdb.h"

int GdmDb_ReadGrammar(struct GdmDb *db, void *bs) __asm__("FUN_080e5580");

static inline struct GdmStrList *GdmDb_AddCmd(struct GdmDb *db, const char *name, int id)
{
    if (db == 0)
        return 0;
    if (GdmDb_Reserve(&db->cmds, &db->n_cmds, id, 4) == 0)
        return 0;
    if (db->cmds[id] != 0)
        return 0;
    if ((db->cmds[id] = mempool_calloc(db->mem)) == 0)
        return 0;
    db->cmds_used++;
    if (name != 0) {
        db->cmds[id]->name = stringpool_add(db->strings, name);
        if (db->cmds[id]->name == 0)
            return 0;
    }
    return db->cmds[id];
}

static inline const char **GdmDb_AddCmdItem(struct GdmDb *db, struct GdmStrList *cmd, const char *name, int id)
{
    if (db == 0 || cmd == 0)
        return 0;
    if (GdmDb_Reserve(&cmd->items, &cmd->n, id, 4) == 0)
        return 0;
    cmd->used++;
    if (name != 0) {
        cmd->items[id] = stringpool_add(db->strings, name);
        if (cmd->items[id] == 0)
            return 0;
    }
    return &cmd->items[id];
}

static inline struct GdmName *GdmDb_AddEnum(struct GdmDb *db, const char *name, int value)
{
    int i;

    if (db == 0)
        return 0;
    i = db->names_used++;
    if (GdmDb_Reserve(&db->enums, &db->n_enums, i, 4) == 0)
        return 0;
    if (db->enums[i] != 0)
        return 0;
    if ((db->enums[i] = mempool_calloc(db->mem)) == 0)
        return 0;
    db->enums[i]->value = value;
    if (name != 0) {
        db->enums[i]->name = stringpool_add(db->strings, name);
        if (db->enums[i]->name == 0)
            return 0;
    }
    return db->enums[i];
}

static inline struct GdmName *GdmDb_AddId(struct GdmDb *db, const char *name, int value)
{
    int i;

    if (db == 0)
        return 0;
    i = db->ids_used++;
    if (GdmDb_Reserve(&db->ids, &db->n_ids, i, 4) == 0)
        return 0;
    if (db->ids[i] != 0)
        return 0;
    if ((db->ids[i] = mempool_calloc(db->mem)) == 0)
        return 0;
    db->ids[i]->value = value;
    if (name != 0) {
        db->ids[i]->name = stringpool_add(db->strings, name);
        if (db->ids[i]->name == 0)
            return 0;
    }
    return db->ids[i];
}

int GdmDb_ReadGrammar(struct GdmDb *db, void *bs)
{
    int count = 0;
    int size = -1;
    int n;
    int id;
    int item;
    int m;
    int value;
    int i;
    struct GdmStrList *cmd;
    const char **text;
    struct GdmName *name;

    if (db == 0 || bs == 0)
        return 2;
    db->grammar = 0;
    if (StarRec_BStrFindBlock(bs, 0x4752414d, &size) != 0 || size < 0)
        return 0;
    if (size == 0)
        return 11;
    if (StarRec_BStrReadInt32(bs, &n) != 0)
        return 18;
    if (n < 0)
        return 11;
    for (i = 0; i < n; i++) {
        if (StarRec_BStrReadInt32(bs, &id) != 0)
            return 18;
        cmd = GdmDb_AddCmd(db, 0, id);
        if (cmd == 0)
            return 11;
        if ((cmd->name = GdmDb_ReadString(db->strings, bs)) == 0)
            return 11;
        if (StarRec_BStrReadInt32(bs, &count) != 0)
            return 18;
        if (count < 0)
            return 11;
        while (count-- != 0) {
            if (StarRec_BStrReadInt32(bs, &item) != 0)
                return 18;
            text = GdmDb_AddCmdItem(db, cmd, 0, item);
            if (text == 0)
                return 1;
            if ((*text = GdmDb_ReadString(db->strings, bs)) == 0)
                return 11;
        }
    }
    if (StarRec_BStrReadInt32(bs, &m) != 0)
        return 18;
    if (m < 0)
        return 11;
    if (m > 0) {
        for (i = 0; i < m; i++) {
            if (StarRec_BStrReadInt32(bs, &value) != 0)
                return 18;
            name = GdmDb_AddEnum(db, 0, value);
            if (name == 0)
                return 1;
            if ((name->name = GdmDb_ReadString(db->strings, bs)) == 0)
                return 1;
        }
    }
    if (StarRec_BStrReadInt32(bs, &m) != 0)
        return 18;
    if (m < 0)
        return 11;
    if (m > 0) {
        for (i = 0; i < m; i++) {
            if (StarRec_BStrReadInt32(bs, &value) != 0)
                return 18;
            name = GdmDb_AddId(db, 0, value);
            if (name == 0)
                return 1;
            if ((name->name = GdmDb_ReadString(db->strings, bs)) == 0)
                return 1;
        }
    }
    db->grammar = 1;
    return 0;
}
