/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef struct {
    char *buf;
    int len;
    int size;
    int pos;
} dynstring_t;

struct ObjectAccessCore {
    void *db;
    void *f4;
    void *mutex;
};

struct OAStrArrays {
    void **items;
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
int StarRec_Crc32Update(int crc, const void *p, int len) __asm__("FUN_08048bd0");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int dynstring_init(dynstring_t **pds) __asm__("FUN_080fc438");
int dynstring_deInit(dynstring_t **pds) __asm__("FUN_080fc518");
int dynstring_sprintf(dynstring_t *ds, const char *fmt, ...) __asm__("FUN_080fc56c");
int Unidb_Exec(void *db, const char *sql, char **err) __asm__("FUN_080b46d4");
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");
void ObjectAccessCore_LogError(struct ObjectAccessCore *core, const char *err) __asm__("FUN_080794b0");
int ObjectAccessCore_FreeStrArrays(struct OAStrArrays *a, int n) __asm__("FUN_080791fc");
int ObjectAccessCore_Object_RowHashcode(int *hashcode, int context, unsigned int cols, void *row)
    __asm__("FUN_0807628c");
int ObjectAccessCore_OICmplx_GetEqualUnlocked(struct ObjectAccessCore *core, int object, int type,
                                              struct OAStrArrays *rows_out, int *count) __asm__("FUN_08078ae4");
int ObjectAccessCore_OICmplx_GetFiltered(struct ObjectAccessCore *core, int object, int type, const char *filter,
                                         const char *order, struct OAStrArrays *rows_out, int *count)
    __asm__("FUN_08078f4c");

extern const char oa_emptySql[] __asm__("s_08282590");
extern const char oa_fmtInt[] __asm__("s_08282cac");
extern const char oa_errHashMutexWait[] __asm__("s_08282cb4");
extern const char oa_sqlObjectTypeOf[] __asm__("s_08282d10");
extern const char oa_errHashNotContact[] __asm__("s_08282d4c");
extern const char oa_errHashNotFound[] __asm__("s_08282da8");
extern const char oa_hashNoName[] __asm__("s_08282df0");
extern const char oa_errHashMultipleNames[] __asm__("s_08282df8");
extern const char oa_orderCategoryNumber[] __asm__("s_08282e48");
extern const char oa_orderType[] __asm__("s_08282e68");
extern const char oa_sqlObjectSetHashcode[] __asm__("s_08282e78");
extern const char oa_sqlSelectHashProperty[] __asm__("s_08282eb0");
extern const char oa_hashPropertyName[] __asm__("s_08282f88");
extern const char oa_sqlInsertHashProperty[] __asm__("s_08282f94");
extern const char oa_sqlUpdateHashProperty[] __asm__("s_0828302c");

int ObjectAccessCore_Object_CalculateHashcode(struct ObjectAccessCore *core, int object, int *hashcode)
    __asm__("FUN_08076308");

int ObjectAccessCore_Object_CalculateHashcode(struct ObjectAccessCore *core, int object, int *hashcode)
{
    char sql[512];
    char num[32];
    dynstring_t *ds;
    int ncol;
    char *err;
    char **res;
    int nrow;
    int count;
    struct OAStrArrays arrays;
    int hash;
    int ret = 1;
    int i;
    int v;

    arrays.items = 0;
    count = 0;
    i = 0;
    hash = 0;
    err = 0;
    sql[0] = oa_emptySql[0];
    memset(sql + 1, 0, sizeof(sql) - 1);
    nrow = 0;
    ncol = 0;
    res = 0;
    ds = 0;
    {
        char *p = num;
        p[0] = oa_emptySql[0];
        memset(p + 1, 0, sizeof(num) - 1);
    }
    if (core == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (dynstring_init(&ds) != 0)
        ret = 8;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0) {
        ret = 7;
        ObjectAccessCore_LogError(core, oa_errHashMutexWait);
    } else {
        StarRec_PAL_sprintf(sql, oa_sqlObjectTypeOf, object);
        if (Unidb_GetTable(core->db, sql, &res, &nrow, &ncol, &err) != 0) {
            ret = 8;
            ObjectAccessCore_LogError(core, err);
            ObjectAccessCore_FreeResult(&err);
        } else {
            if (ncol == 1 && nrow == 1) {
                int type = StarRec_PAL_atoi32(res[1]);
                if (type != 1 && type != 2) {
                    ret = 4;
                    ObjectAccessCore_LogError(core, oa_errHashNotContact);
                }
            } else {
                ret = 10;
                ObjectAccessCore_LogError(core, oa_errHashNotFound);
            }
            Unidb_FreeTable(res);
        }
        if (ret == 1) {
            ret = ObjectAccessCore_OICmplx_GetEqualUnlocked(core, object, 1, &arrays, &count);
            if (ret == 1) {
                switch (count) {
                case 0:
                    hash = StarRec_Crc32Update(hash, oa_hashNoName, StarRec_PAL_strlen(oa_hashNoName));
                    break;
                case 1:
                    if (arrays.items != 0)
                        ret = ObjectAccessCore_Object_RowHashcode(&hash, 1, 7, arrays.items[0]);
                    break;
                default:
                    if (count != 1) {
                        ObjectAccessCore_LogError(core, oa_errHashMultipleNames);
                        ret = 10;
                    }
                }
            }
        }
        if (ret == 1) {
            ret = ObjectAccessCore_FreeStrArrays(&arrays, count);
            if (ret == 1)
                ret = ObjectAccessCore_OICmplx_GetFiltered(core, object, 2, 0, oa_orderCategoryNumber, &arrays, &count);
        }
        for (i = 0; i < count && ret == 1 && arrays.items != 0; i++)
            ret = ObjectAccessCore_Object_RowHashcode(&hash, 2, 8, arrays.items[i]);
        if (ret == 1) {
            ret = ObjectAccessCore_FreeStrArrays(&arrays, count);
            if (ret == 1)
                ret = ObjectAccessCore_OICmplx_GetFiltered(core, object, 5, 0, oa_orderType, &arrays, &count);
        }
        for (i = 0; i < count && ret == 1 && arrays.items != 0; i++)
            ret = ObjectAccessCore_Object_RowHashcode(&hash, 5, 9, arrays.items[i]);
        if (ret == 1) {
            ret = ObjectAccessCore_FreeStrArrays(&arrays, count);
            if (ret == 1)
                ret = ObjectAccessCore_OICmplx_GetEqualUnlocked(core, object, 4, &arrays, &count);
        }
        for (i = 0; i < count && ret == 1 && arrays.items != 0; i++)
            ret = ObjectAccessCore_Object_RowHashcode(&hash, 4, 4, arrays.items[i]);
        if (ret == 1) {
            ret = ObjectAccessCore_FreeStrArrays(&arrays, count);
            if (ret == 1)
                ret = ObjectAccessCore_OICmplx_GetFiltered(core, object, 3, 0, oa_orderType, &arrays, &count);
        }
        for (i = 0; i < count && ret == 1 && arrays.items != 0; i++)
            ret = ObjectAccessCore_Object_RowHashcode(&hash, 3, 4, arrays.items[i]);
        if (ret == 1) {
            ret = ObjectAccessCore_FreeStrArrays(&arrays, count);
            if (ret == 1) {
                StarRec_PAL_sprintf(num, oa_fmtInt, hash);
                StarRec_PAL_sprintf(sql, oa_sqlObjectSetHashcode, hash, object);
                if (Unidb_Exec(core->db, sql, &err) != 0) {
                    ret = 8;
                    ObjectAccessCore_FreeResult(&err);
                } else if (hashcode != 0)
                    *hashcode = hash;
                if (ret == 1) {
                    if (dynstring_sprintf(ds, oa_sqlSelectHashProperty, object, oa_hashPropertyName) != 0)
                        ret = 8;
                    else if (Unidb_GetTable(core->db, ds ? ds->buf : 0, &res, &nrow, &ncol, &err) != 0) {
                        ret = 8;
                        ObjectAccessCore_FreeResult(&err);
                    }
                    if (ret == 1) {
                        if (nrow == 0) {
                            Unidb_FreeTable(res);
                            v = StarRec_Crc32Update(0, num, StarRec_PAL_strlen(num));
                            if (dynstring_sprintf(ds, oa_sqlInsertHashProperty, oa_hashPropertyName, v, object) != 0)
                                ret = 8;
                        } else if (nrow == 1) {
                            v = StarRec_PAL_atoi32(res[ncol]);
                            Unidb_FreeTable(res);
                            v = StarRec_Crc32Update(v, num, StarRec_PAL_strlen(num));
                            if (dynstring_sprintf(ds, oa_sqlUpdateHashProperty, v, object, oa_hashPropertyName) != 0)
                                ret = 8;
                        } else {
                            ret = 7;
                            Unidb_FreeTable(res);
                        }
                        if (ret == 1) {
                            if (Unidb_Exec(core->db, ds ? ds->buf : 0, &err) != 0) {
                                ret = 8;
                                ObjectAccessCore_FreeResult(&err);
                            }
                        }
                    }
                }
            }
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    if (ds != 0)
        dynstring_deInit(&ds);
    return ret;
}
