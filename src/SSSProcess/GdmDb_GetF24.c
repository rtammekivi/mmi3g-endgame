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

int GdmDb_GetF24(struct GdmDb *db) __asm__("FUN_08053652");

int GdmDb_GetF24(struct GdmDb *db)
{
    int ret = -1;

    if (db != 0)
        ret = db->f24;
    return ret;
}
