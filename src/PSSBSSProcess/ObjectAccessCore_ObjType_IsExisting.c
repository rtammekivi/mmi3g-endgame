/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ObjectAccessCore {
    void *f0;
    void *db;
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int ObjectAccessCore_QueryCount(struct ObjectAccessCore *core, const char *sql) __asm__("FUN_08079be4");

extern const char oa_emptySql[] __asm__("d_0828311e+2");
extern const char oa_sqlObjTypeCount[] __asm__("s_0828353c");

int ObjectAccessCore_ObjType_IsExisting(struct ObjectAccessCore *core, int id) __asm__("FUN_08076f98");

int ObjectAccessCore_ObjType_IsExisting(struct ObjectAccessCore *core, int id)
{
    char sql[512];

    sql[0] = oa_emptySql[0];
    memset(sql + 1, 0, sizeof(sql) - 1);
    if (core == 0)
        return 4;
    if (core->db == 0)
        return 13;
    StarRec_PAL_sprintf(sql, oa_sqlObjTypeCount, id);
    return ObjectAccessCore_QueryCount(core, sql);
}
