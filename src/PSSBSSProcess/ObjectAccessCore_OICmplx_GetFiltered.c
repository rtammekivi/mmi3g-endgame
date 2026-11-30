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
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");
int ObjectAccessCore_CmplxType_GetName(struct ObjectAccessCore *core, int id, dynstring_t *name)
    __asm__("FUN_08077004");

extern const char oa_sqlSelectByObjectOpen[] __asm__("s_08283be0");
extern const char oa_sqlAndFilter[] __asm__("s_08283c08");
extern const char oa_sqlOrderBy[] __asm__("s_08283c14");
extern const char oa_sqlEnd[] __asm__("d_08283c21+3");

int ObjectAccessCore_OICmplx_GetFiltered(struct ObjectAccessCore *core, int object, int type, const char *filter,
                                         const char *order, void ***rows_out, int *count) __asm__("FUN_08078f4c");

int ObjectAccessCore_OICmplx_GetFiltered(struct ObjectAccessCore *core, int object, int type, const char *filter,
                                         const char *const order, void ***const rows_out, int *const count)
{
    dynstring_t *sql;
    dynstring_t *name;
    int cols;
    char *err;
    char **res;
    int rows;
    int ret;
    int i;
    int j;

    err = 0;
    res = 0;
    sql = 0;
    name = 0;
    rows = 0;
    cols = 0;
    if (core == 0)
        ret = 4;
    else if (rows_out == 0)
        ret = 4;
    else if (*rows_out != 0)
        ret = 4;
    else if (count == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (dynstring_init(&sql) != 0)
        ret = 8;
    else if (dynstring_init(&name) != 0)
        ret = 8;
    else if ((ret = ObjectAccessCore_CmplxType_GetName(core, type, name)) != 1)
        ;
    else {
        if (dynstring_sprintf(sql, oa_sqlSelectByObjectOpen, name ? name->buf : 0, object) != 0)
            ret = 7;
        if (ret == 1) {
            if (filter != 0) {
                if (dynstring_append(sql, oa_sqlAndFilter, filter) != 0)
                    ret = 7;
            }
        }
        if (ret == 1) {
            if (order != 0) {
                if (dynstring_append(sql, oa_sqlOrderBy, order) != 0)
                    ret = 7;
            }
        }
        if (ret == 1) {
            if (dynstring_append(sql, oa_sqlEnd) != 0)
                ret = 7;
            else if (Unidb_GetTable(core->db, sql ? sql->buf : 0, &res, &rows, &cols, &err) != 0) {
                ret = 8;
                ObjectAccessCore_FreeResult(&err);
            } else {
                if (cols > 0) {
                    *count = rows;
                    if (rows > 0) {
                        *rows_out = internStarRec_PAL_calloc(rows, sizeof(void *));
                        if (*rows_out == 0)
                            ret = 6;
                        else {
                            for (i = 0; (i < rows) & (ret == 1); i++) {
                                if (GCFStrArray_Init(&(*rows_out)[i]) != 0)
                                    ret = 7;
                            }
                            for (i = 0; (i < rows) & (ret == 1); i++) {
                                for (j = 0; (j < cols) & (ret == 1); j++) {
                                    if (GCFStrArray_Add((*rows_out)[i], res[cols * (i + 1) + j]) != 0)
                                        ret = 7;
                                }
                            }
                            if (ret != 1) {
                                for (i = 0; i < rows; i++) {
                                    if (rows_out[i] != 0)
                                        GCFStrArray_DeInit(&(*rows_out)[i]);
                                }
                                internStarRec_PAL_free(*rows_out);
                                *rows_out = 0;
                            }
                        }
                    }
                } else if (cols == 0)
                    *count = 0;
                else
                    ret = 7;
                Unidb_FreeTable(res);
            }
        }
    }
    if (name != 0)
        dynstring_deInit(&name);
    if (sql != 0)
        dynstring_deInit(&sql);
    return ret;
}
