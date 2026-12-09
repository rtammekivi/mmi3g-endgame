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
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
int Unidb_LastInsertRowid(void *db) __asm__("FUN_080b4c08");

extern const char oa_sqlCmplxTypeNameByPid2[] __asm__("s_0828357c");
extern const char oa_sqlObjectCount[] __asm__("s_082835e4");
extern const char oa_sqlInsertInto[] __asm__("s_08283618");
extern const char oa_sqlCommaField[] __asm__("d_08283632+2");
extern const char oa_sqlValues[] __asm__("s_08283638");
extern const char oa_sqlCommaQuoted[] __asm__("s_08283644");
extern const char oa_sqlCloseParen[] __asm__("d_0828364a+2");
extern const char oa_sqlItemByRowid[] __asm__("s_08283650");

int ObjectAccessCore_OICmplx_Add(struct ObjectAccessCore *core, int object, int type, void *values, int *item)
    __asm__("FUN_08077254");

int ObjectAccessCore_OICmplx_Add(struct ObjectAccessCore *core, int object, int type, void *values, int *const item)
{
    unsigned int nvalues;
    dynstring_t *sql;
    int cols;
    char *err;
    char **res;
    int rows;
    dynstring_t *name;
    struct ObjectAccessCmplxField *flds;
    int nflds;
    char *value;
    int ret = 1;
    int i;
    char *q;
    int rowid;

    rows = 0;
    cols = 0;
    res = 0;
    err = 0;
    rowid = 0;
    nflds = 0;
    nvalues = 0;
    value = 0;
    sql = 0;
    name = 0;
    flds = 0;
    if (core == 0)
        ret = 4;
    else if (values == 0)
        ret = 4;
    else if (item == 0)
        ret = 4;
    else if (GCFStrArray_GetNumOfItems(values, &nvalues) != 0)
        ret = 7;
    else if (dynstring_init(&sql) != 0)
        ret = 8;
    else if (core->f4 == 0)
        ret = 13;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        if (dynstring_sprintf(sql, oa_sqlCmplxTypeNameByPid2, type) != 0)
            ret = 7;
        else if (Unidb_GetTable(core->db, sql ? sql->buf : 0, &res, &rows, &cols, &err) != 0) {
            ret = 8;
            ObjectAccessCore_FreeResult(&err);
        } else {
            if (cols != 1 || rows != 1 || dynstring_init(&name) != 0 || dynstring_sprintf(name, res[cols]) != 0)
                ret = 8;
            Unidb_FreeTable(res);
        }
        if (ret == 1) {
            if (dynstring_sprintf(sql, oa_sqlObjectCount, object) != 0)
                ret = 8;
            else if (Unidb_GetTable(core->db, sql ? sql->buf : 0, &res, &rows, &cols, &err) != 0) {
                ret = 8;
                ObjectAccessCore_FreeResult(&err);
            } else {
                if (cols == 1 && rows == 1) {
                    if (StarRec_PAL_atoi32(res[1]) == 0)
                        ret = 8;
                }
                Unidb_FreeTable(res);
            }
        }
        if (ret == 1) {
            if ((ret = sObjectAccessCore_CmplxType_GetFields(core, type, &flds, &nflds)) != 1)
                ;
            else if (nvalues != nflds)
                ret = 4;
            else if (dynstring_sprintf(sql, oa_sqlInsertInto, name ? name->buf : 0) != 0)
                ret = 8;
            else {
                for (i = 0; (i < nflds) & (ret == 1); i++) {
                    if (dynstring_append(sql, oa_sqlCommaField, flds[i].name) != 0)
                        ret = 8;
                }
                if (ret == 1) {
                    if (dynstring_append(sql, oa_sqlValues, object) != 0)
                        ret = 8;
                }
                for (i = 0; (i < nflds) & (ret == 1); i++) {
                    if (GCFStrArray_Get(values, i, &value) != 0)
                        ret = 7;
                    else {
                        switch (flds[i].fieldType) {
                        case 1:
                            if (dynstring_append(sql, oa_sqlCommaField, value) != 0)
                                ret = 8;
                            break;
                        case 2:
                            q = Unidb_Quote(value);
                            if (q == 0)
                                ret = 6;
                            else {
                                if (dynstring_append(sql, oa_sqlCommaQuoted, q) != 0)
                                    ret = 8;
                                Unidb_Free(q);
                            }
                            break;
                        default:
                            ret = 8;
                        }
                    }
                }
                if (dynstring_append(sql, oa_sqlCloseParen) != 0)
                    ret = 8;
                else if (Unidb_Exec(core->db, sql ? sql->buf : 0, &err) != 0) {
                    ret = 8;
                    ObjectAccessCore_FreeResult(&err);
                } else
                    rowid = Unidb_LastInsertRowid(core->db);
            }
            if (flds != 0)
                StarRec_PAL_free(flds);
            if (ret == 1) {
                res = 0;
                if (dynstring_sprintf(sql, oa_sqlItemByRowid, name ? name->buf : 0, rowid) != 0)
                    ret = 8;
                else if (Unidb_GetTable(core->db, sql ? sql->buf : 0, &res, &rows, &cols, &err) != 0) {
                    ret = 8;
                    ObjectAccessCore_FreeResult(&err);
                } else if (rows == 1 && cols == 1)
                    *item = StarRec_PAL_atoi32(res[1]);
                else
                    ret = 7;
                Unidb_FreeTable(res);
            }
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    if (sql != 0)
        dynstring_deInit(&sql);
    if (name != 0)
        dynstring_deInit(&name);
    return ret;
}
