/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */

struct GdmVersionEntry;

struct GdmDb {
    char f0[0x84];
    unsigned int n_cpd;
    int f88;
    struct GdmVersionEntry **cpd;
    unsigned int n_grd;
    int f94;
    struct GdmVersionEntry **grd;
    char info[0x28];
    char guid[0x24];
    int numeric;
};

unsigned int GdmDb_GetNumGrd(struct GdmDb *db) __asm__("FUN_08053dbc");

unsigned int GdmDb_GetNumGrd(struct GdmDb *db)
{
    unsigned int ret = -1;

    if (db != 0)
        ret = db->n_grd;
    return ret;
}
