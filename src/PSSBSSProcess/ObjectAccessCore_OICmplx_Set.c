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

int dynstring_init(dynstring_t **pds);
int dynstring_deInit(dynstring_t **pds);
int dynstring_sprintf(dynstring_t *ds, const char *fmt, ...);
int dynstring_append(dynstring_t *ds, const char *fmt, ...);
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
int Unidb_Exec(void *db, const char *sql, char **err) __asm__("FUN_080b46d4");
char *Unidb_Quote(const char *s) __asm__("FUN_080b4e64");
void Unidb_Free(char *p) __asm__("FUN_080b455c");
int GCFStrArray_GetNumOfItems(void *a, int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, int i, char **s) __asm__("FUN_08047334");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");
int ObjectAccessCore_CmplxType_GetName(struct ObjectAccessCore *core, int id, dynstring_t *name)
    __asm__("FUN_08077004");

extern const char oa_sqlCmplxTypeFields[] __asm__("s_08283988");
extern const char oa_sqlUpdateSet[] __asm__("s_082839dc");
extern const char oa_sqlComma[] __asm__("d_082834be+1066");
extern const char oa_sqlFieldNum[] __asm__("d_082834be+1326");
extern const char oa_sqlFieldStr[] __asm__("s_082839f0");
extern const char oa_sqlWhereItem[] __asm__("s_082839f8");

int ObjectAccessCore_OICmplx_Set(struct ObjectAccessCore *core, int item, int type, void *fields) __asm__("FUN_08077c44");

int ObjectAccessCore_OICmplx_Set(struct ObjectAccessCore *core, int item, int type, void *fields)
{
    dynstring_t *sql;
    dynstring_t *name;
    int cols;
    char *err;
    char **res;
    int rows;
    int n;
    char *s;
    int ret;
    int i;
    char *q;

    err = 0;
    sql = 0;
    name = 0;
    res = 0;
    rows = 0;
    cols = 0;
    i = 0;
    n = 0;
    s = 0;
    if (core == 0)
        ret = 4;
    else if (fields == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (dynstring_init(&sql) != 0)
        ret = 8;
    else if (dynstring_init(&name) != 0)
        ret = 8;
    else if ((ret = ObjectAccessCore_CmplxType_GetName(core, type, name)) == 1) {
        if (dynstring_sprintf(sql, oa_sqlCmplxTypeFields, type) != 0)
            ret = 7;
        else {
            if (Unidb_GetTable(core->db, sql ? sql->buf : 0, &res, &rows, &cols, &err) != 0) {
                ret = 8;
                ObjectAccessCore_FreeResult(&err);
            } else {
                if (GCFStrArray_GetNumOfItems(fields, &n) != 0)
                    ret = 7;
                else if (n != rows)
                    ret = 4;
                else if (cols != 2)
                    ret = 8;
                else if (dynstring_sprintf(sql, oa_sqlUpdateSet, name ? name->buf : 0) != 0)
                    ret = 7;
                for (i = 0; i < rows && ret == 1; i++) {
                    if (i > 0) {
                        if (dynstring_append(sql, oa_sqlComma) != 0)
                            ret = 7;
                    }
                    if (dynstring_append(sql, res[cols * (i + 1)]) != 0)
                        ret = 7;
                    else if (GCFStrArray_Get(fields, i, &s) != 0)
                        ret = 7;
                    else {
                        switch (StarRec_PAL_atoi32(res[cols * (i + 1) + 1])) {
                        case 1:
                            if (dynstring_append(sql, oa_sqlFieldNum, s) != 0)
                                ret = 7;
                            break;
                        case 2:
                            if ((q = Unidb_Quote(s)) != 0) {
                                if (dynstring_append(sql, oa_sqlFieldStr, q) != 0)
                                    ret = 7;
                                Unidb_Free(q);
                            } else
                                ret = 6;
                            break;
                        default:
                            ret = 7;
                        }
                    }
                }
                if (ret == 1) {
                    if (dynstring_append(sql, oa_sqlWhereItem, item) != 0)
                        ret = 7;
                }
                Unidb_FreeTable(res);
            }
        }
        if (ret == 1) {
            if (Unidb_Exec(core->db, sql ? sql->buf : 0, &err) != 0) {
                ret = 8;
                ObjectAccessCore_FreeResult(&err);
            }
        }
    }
    if (name != 0)
        dynstring_deInit(&name);
    if (sql != 0)
        dynstring_deInit(&sql);
    return ret;
}
