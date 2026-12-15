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

struct GdmVersionEntry **GdmDb_GetGrd(struct GdmDb *db) __asm__("FUN_08053dd4");

struct GdmVersionEntry **GdmDb_GetGrd(struct GdmDb *db)
{
    struct GdmVersionEntry **ret = 0;

    if (db != 0)
        ret = db->grd;
    return ret;
}
