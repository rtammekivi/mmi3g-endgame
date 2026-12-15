/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer -fno-cse-follow-jumps */

struct GdmDbItem {
    const char *name;
    int value;
};

struct GdmDbEnt {
    const char *name;
    int n_fields;
    int f8;
    struct GdmDbItem **fields;
    int n_params;
    int f20;
    struct GdmDbItem **params;
    int slot;
};

struct GdmDb {
    void *strings;
    void *mem;
    int f8;
    int n_cmds;
    struct GdmDbEnt **cmds;
    int f20;
    int f24;
    int f28;
    int loaded;
};

int GdmDb_GetFieldEntry(struct GdmDb *db, const int id, const int i) __asm__("FUN_08053700");

int GdmDb_GetFieldEntry(struct GdmDb *db, const int id, const int i)
{
    int ret = -1;

    if (db != 0)
        if (id >= 0)
            if (id < db->n_cmds)
                if (db->cmds != 0) {
                    ret = (int)db->cmds[id];
                    if (ret != 0 && i >= 0 && i < ((struct GdmDbEnt *)ret)->n_fields) {
                        if (((struct GdmDbEnt *)ret)->fields != 0) {
                            ret = (int)((struct GdmDbEnt *)ret)->fields[i];
                            if (ret != 0)
                                ret = (int)((struct GdmDbItem *)ret)->value;
                            else
                                ret = -1;
                        } else
                            ret = -1;
                    } else
                        ret = -1;
                }
    return ret;
}
