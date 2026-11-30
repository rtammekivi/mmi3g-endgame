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
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
char *Unidb_Quote(const char *s) __asm__("FUN_080b4e64");
void Unidb_Free(char *p) __asm__("FUN_080b455c");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

extern const char oa_sqlDevicesByProp[] __asm__("s_0828243c");
extern const char oa_sqlDevPropTable[] __asm__("s_0828246c");
extern const char oa_sqlWhereDevGroup[] __asm__("s_08282488");
extern const char oa_sqlDevPropMatch[] __asm__("s_082824a4");
extern const char oa_sqlOrderByDevice[] __asm__("s_0828250c");

int ObjectAccessCore_DevProp_GetDevices(struct ObjectAccessCore *core, int group, void *names, void *values, void *ids)
    __asm__("FUN_08075420");

int ObjectAccessCore_DevProp_GetDevices(struct ObjectAccessCore *core, int group, void *names, void *values,
                                        void *const ids)
{
    unsigned int nNames;
    unsigned int nValues;
    dynstring_t *sql;
    char *name;
    char *value;
    int cols;
    char *err;
    char **res;
    int rows;
    int ret = 1;
    int i;
    char *q;
    char *v;

    err = 0;
    res = 0;
    rows = 0;
    cols = 0;
    nNames = 0;
    nValues = 0;
    i = 0;
    name = 0;
    value = 0;
    sql = 0;
    if (core == 0)
        ret = 4;
    else if (names == 0)
        ret = 4;
    else if (values == 0)
        ret = 4;
    else if (ids == 0)
        ret = 4;
    else if (GCFStrArray_GetNumOfItems(names, &nNames) != 0)
        ret = 7;
    else if (GCFStrArray_GetNumOfItems(values, &nValues) != 0)
        ret = 7;
    else if (nValues != nNames)
        ret = 4;
    else if (nValues == 0)
        ret = 4;
    else if (dynstring_init(&sql) != 0)
        ret = 8;
    else if (core->f4 == 0)
        ret = 13;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        i = 0;
        if (dynstring_sprintf(sql, oa_sqlDevicesByProp) != 0)
            ret = 7;
        else {
            for (i = 0; (i < nValues) & (ret == 1); i++) {
                if (dynstring_append(sql, oa_sqlDevPropTable, i) != 0)
                    ret = 7;
            }
        }
        if (ret == 1) {
            if (dynstring_append(sql, oa_sqlWhereDevGroup, group) != 0)
                ret = 7;
        }
        for (i = 0; (i < nNames) & (ret == 1); i++) {
            if (GCFStrArray_Get(names, i, &name) != 0 || GCFStrArray_Get(values, i, &value) != 0) {
                i = nNames;
                ret = 7;
            } else {
                q = Unidb_Quote(name);
                v = Unidb_Quote(value);
                if (dynstring_append(sql, oa_sqlDevPropMatch, i, i, q, i, v) != 0)
                    ret = 7;
                Unidb_Free(q);
                Unidb_Free(v);
            }
        }
        if (ret == 1) {
            if (dynstring_append(sql, oa_sqlOrderByDevice) != 0)
                ret = 7;
        }
        if (ret == 1) {
            if (Unidb_GetTable(core->db, sql ? sql->buf : 0, &res, &rows, &cols, &err) != 0) {
                ret = 8;
                ObjectAccessCore_FreeResult(&err);
            } else if (cols == 1) {
                for (i = 1; i <= rows; i++) {
                    if (GCFStrArray_Add(ids, res[i]) != 0) {
                        i = rows + 1;
                        ret = 8;
                    }
                }
            }
            Unidb_FreeTable(res);
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    if (sql != 0)
        dynstring_deInit(&sql);
    return ret;
}
