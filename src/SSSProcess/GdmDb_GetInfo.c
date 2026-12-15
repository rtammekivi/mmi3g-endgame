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

const char *GdmDb_GetInfo(struct GdmDb *db) __asm__("FUN_08053dec");

const char *GdmDb_GetInfo(struct GdmDb *db)
{
    const char *ret = 0;

    if (db != 0)
        ret = db->info;
    return ret;
}
