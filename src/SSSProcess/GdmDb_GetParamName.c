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

const char *GdmDb_GetParamName(struct GdmDb *db, const int id, const int i) __asm__("FUN_0805380e");

const char *GdmDb_GetParamName(struct GdmDb *db, const int id, const int i)
{
    const char *ret = 0;

    if (db != 0)
        if (id >= 0)
            if (id < db->n_cmds)
                if (db->cmds != 0) {
                    ret = (const char *)db->cmds[id];
                    if (ret != 0 && i >= 0 && i < ((struct GdmDbEnt *)ret)->n_params) {
                        if (((struct GdmDbEnt *)ret)->params != 0) {
                            ret = (const char *)((struct GdmDbEnt *)ret)->params[i];
                            if (ret != 0)
                                ret = (const char *)((struct GdmDbItem *)ret)->name;
                            else
                                ret = 0;
                        } else
                            ret = 0;
                    } else
                        ret = 0;
                }
    return ret;
}
