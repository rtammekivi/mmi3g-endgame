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
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");
int ObjectAccessCore_CmplxType_GetName(struct ObjectAccessCore *core, int id, dynstring_t *name)
    __asm__("FUN_08077004");

extern const char oa_sqlCmplxCount[] __asm__("s_082835b4");

int ObjectAccessCore_OICmplx_GetCount(struct ObjectAccessCore *core, int object, int type, int *count)
    __asm__("FUN_08077100");

int ObjectAccessCore_OICmplx_GetCount(struct ObjectAccessCore *core, int object, int type, int *count)
{
    int ret;
    dynstring_t *sql;
    dynstring_t *name;
    int cols;
    char *err;
    char **res;
    int rows;

    rows = 0;
    cols = 0;
    res = 0;
    err = 0;
    sql = 0;
    name = 0;
    if (core == 0)
        ret = 4;
    else if (count == 0)
        ret = 4;
    else {
        ret = 8;
        if (dynstring_init(&sql) == 0 && dynstring_init(&name) == 0) {
            ret = 13;
            if (core->f4 != 0) {
                ret = 7;
                if (StarRec_PAL_MutexWait(core->mutex) == 0) {
                    ret = ObjectAccessCore_CmplxType_GetName(core, type, name);
                    if (ret == 1) {
                        if (dynstring_sprintf(sql, oa_sqlCmplxCount, name ? name->buf : 0, object) != 0)
                            ret = 7;
                        else if (Unidb_GetTable(core->db, sql ? sql->buf : 0, &res, &rows, &cols, &err) != 0) {
                            ret = 8;
                            ObjectAccessCore_FreeResult(&err);
                        } else {
                            if (cols == 1 && rows == 1)
                                *count = StarRec_PAL_atoi32(res[1]);
                            else
                                ret = 8;
                            Unidb_FreeTable(res);
                        }
                    }
                    if (StarRec_PAL_MutexSignal(core->mutex) != 0)
                        ret = 7;
                }
            }
        }
    }
    if (name != 0)
        dynstring_deInit(&name);
    if (sql != 0)
        dynstring_deInit(&sql);
    return ret;
}
