/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef struct {
    char *buf;
    int len;
    int size;
    int pos;
} dynstring_t;

struct ObjectAccessCmplxField {
    int type;
    char name[256];
    int fieldType;
};

struct ObjectAccessCore {
    void *db;
    void *f4;
    void *mutex;
};

int dynstring_init(dynstring_t **pds);
int dynstring_reset(dynstring_t *ds);
int dynstring_deInit(dynstring_t **pds);
int dynstring_sprintf(dynstring_t *ds, const char *fmt, ...);
int dynstring_append(dynstring_t *ds, const char *fmt, ...);
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
void StarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
int Unidb_Exec(void *db, const char *sql, char **err) __asm__("FUN_080b46d4");
char *Unidb_Quote(const char *s) __asm__("FUN_080b4e64");
void Unidb_Free(char *p) __asm__("FUN_080b455c");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");
int sObjectAccessCore_CmplxType_GetFields(struct ObjectAccessCore *core, int type, struct ObjectAccessCmplxField **fields,
                                          int *count) __asm__("FUN_08073c3c");

extern const char oa_sqlCmplxTypeNameByPid[] __asm__("s_0828387c");
extern const char oa_sqlUpdateSet[] __asm__("s_082839dc");
extern const char oa_sqlComma[] __asm__("d_082834be+1066");
extern const char oa_sqlFieldAssign[] __asm__("d_082834be+1366");
extern const char oa_sqlQuoted[] __asm__("s_08283a18");
extern const char oa_sqlWhereItemPid[] __asm__("s_08283a20");

int ObjectAccessCore_OICmplx_SetFields(struct ObjectAccessCore *core, int item, int type, void *names, void *values)
    __asm__("FUN_08077ecc");

int ObjectAccessCore_OICmplx_SetFields(struct ObjectAccessCore *core, int item, int type, void *names,
                                       void *const values)
{
    unsigned int nnames;
    unsigned int nvalues;
    dynstring_t *sql;
    int cols;
    char *err;
    char **res;
    int rows;
    dynstring_t *name;
    struct ObjectAccessCmplxField *flds;
    int nflds;
    char *field;
    char *value;
    int ret = 1;
    unsigned int i;
    int j;
    char *q;

    rows = 0;
    cols = 0;
    res = 0;
    err = 0;
    j = 0;
    nflds = 0;
    flds = 0;
    nvalues = 0;
    nnames = 0;
    sql = 0;
    name = 0;
    i = 0;
    field = 0;
    value = 0;
    if (core == 0)
        ret = 4;
    else if (names == 0)
        ret = 4;
    else if (values == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (GCFStrArray_GetNumOfItems(names, &nnames) != 0)
        ret = 7;
    else if (GCFStrArray_GetNumOfItems(values, &nvalues) != 0)
        ret = 7;
    else if (nvalues != nnames)
        ret = 7;
    else if (dynstring_init(&sql) != 0)
        ret = 8;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        if (dynstring_sprintf(sql, oa_sqlCmplxTypeNameByPid, type) != 0)
            ret = 7;
        else if (Unidb_GetTable(core->db, sql ? sql->buf : 0, &res, &rows, &cols, &err) != 0) {
            ret = 8;
            ObjectAccessCore_FreeResult(&err);
        } else if (cols != 1 || rows != 1 || dynstring_init(&name) != 0 || dynstring_sprintf(name, res[cols]) != 0)
            ret = 8;
        if (ret == 1) {
            if ((ret = sObjectAccessCore_CmplxType_GetFields(core, type, &flds, &nflds)) == 1) {
                if (dynstring_reset(sql) != 0 || dynstring_sprintf(sql, oa_sqlUpdateSet, name ? name->buf : 0) != 0)
                    ret = 8;
            }
        }
        if (ret == 1) {
            for (i = 0; i < nvalues && ret == 1; i++) {
                field = 0;
                value = 0;
                if (i != 0) {
                    if (dynstring_append(sql, oa_sqlComma) != 0)
                        ret = 8;
                }
                if (GCFStrArray_Get(names, i, &field) != 0 || GCFStrArray_Get(values, i, &value) != 0
                    || dynstring_append(sql, oa_sqlFieldAssign, field) != 0)
                    ret = 8;
                for (j = 0; flds != 0 && j < nflds && ret == 1; j++) {
                    if (StarRec_PAL_strcmp(flds[j].name, field) == 0) {
                        switch (flds[j].fieldType) {
                        case 1:
                            if (dynstring_append(sql, value) != 0)
                                ret = 8;
                            break;
                        case 2:
                            q = Unidb_Quote(value);
                            if (dynstring_append(sql, oa_sqlQuoted, q) != 0)
                                ret = 8;
                            Unidb_Free(q);
                            break;
                        default:
                            ret = 8;
                        }
                        j = nflds;
                    }
                }
            }
            if (ret == 1) {
                if (dynstring_append(sql, oa_sqlWhereItemPid, item) != 0)
                    ret = 8;
                else if (Unidb_Exec(core->db, sql ? sql->buf : 0, &err) != 0) {
                    ret = 8;
                    ObjectAccessCore_FreeResult(&err);
                }
            }
        }
        if (res != 0)
            Unidb_FreeTable(res);
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    if (flds != 0)
        StarRec_PAL_free(flds);
    if (sql != 0)
        dynstring_deInit(&sql);
    if (name != 0)
        dynstring_deInit(&name);
    __asm__ ("" : : "r" (ret));
    return ret;
}
