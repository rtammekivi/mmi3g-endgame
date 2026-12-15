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

const char *GdmDb_GetCommandName(struct GdmDb *db, const int id) __asm__("FUN_080535d0");

const char *GdmDb_GetCommandName(struct GdmDb *db, const int id)
{
    const char *ret = 0;

    if (db != 0)
        if (id >= 0)
            if (id < db->n_cmds)
                if (db->cmds != 0) {
                    ret = (const char *)db->cmds[id];
                    if (ret != 0)
                        ret = (const char *)((struct GdmDbEnt *)ret)->name;
                    else
                        ret = 0;
                }
    return ret;
}
