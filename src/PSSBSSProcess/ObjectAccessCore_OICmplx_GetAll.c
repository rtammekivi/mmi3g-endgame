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

struct OA_item {
    int id;
    void *fields;
};

int dynstring_init(dynstring_t **pds);
int dynstring_deInit(dynstring_t **pds);
int dynstring_sprintf(dynstring_t *ds, const char *fmt, ...);
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void internStarRec_PAL_free(void *p) __asm__("FUN_08047b30");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

extern const char oa_sqlCmplxTypes[] __asm__("s_08283b38");
extern const char oa_sqlCountByObject[] __asm__("s_082835b4");
extern const char oa_sqlSelectByObject[] __asm__("s_08283b68");

int ObjectAccessCore_OICmplx_GetAll(struct ObjectAccessCore *core, int object, struct OA_item **items, int *count)
    __asm__("FUN_080784e8");

int ObjectAccessCore_OICmplx_GetAll(struct ObjectAccessCore *const core, int object, struct OA_item **items, int *count)
{
    dynstring_t *sql;
    int tcols;
    char *err;
    char **tres;
    int trows;
    int cols;
    char **res;
    int rows;
    int total;
    int k;
    int ret = 1;
    int i;
    int j;
    int m;

    err = 0;
    tres = 0;
    res = 0;
    sql = 0;
    trows = 0;
    tcols = 0;
    rows = 0;
    cols = 0;
    total = 0;
    k = 0;
    if (core == 0)
        ret = 4;
    else if (items == 0)
        ret = 4;
    else if (*items != 0)
        ret = 4;
    else if (count == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (dynstring_init(&sql) != 0)
        ret = 8;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        if (Unidb_GetTable(core->db, oa_sqlCmplxTypes, &tres, &trows, &tcols, &err) != 0) {
            ret = 8;
            ObjectAccessCore_FreeResult(&err);
        } else {
            if (tcols == 2) {
                for (i = 0; (i < trows) & (ret == 1); i++) {
                    if (dynstring_sprintf(sql, oa_sqlCountByObject, tres[tcols * (i + 1) + 1], object) != 0)
                        ret = 7;
                    else if (Unidb_GetTable(core->db, sql ? sql->buf : 0, &res, &rows, &cols, &err) != 0) {
                        ret = 8;
                        ObjectAccessCore_FreeResult(&err);
                    } else {
                        if (cols == 1 && rows == 1)
                            total += StarRec_PAL_atoi32(res[1]);
                        Unidb_FreeTable(res);
                    }
                }
            }
            *count = total;
        }
        if (ret == 1) {
            *items = internStarRec_PAL_calloc(total, sizeof(struct OA_item));
            if (*items != 0) {
                for (i = 0; (i < total) & (ret == 1); i++) {
                    if (GCFStrArray_Init(&(*items)[i].fields) != 0)
                        ret = 8;
                }
                for (i = 0; (i < trows) & (ret == 1); i++) {
                    if (dynstring_sprintf(sql, oa_sqlSelectByObject, tres[tcols * (i + 1) + 1], object) != 0)
                        ret = 7;
                    else if (Unidb_GetTable(core->db, sql ? sql->buf : 0, &res, &rows, &cols, &err) != 0) {
                        ret = 8;
                        ObjectAccessCore_FreeResult(&err);
                    } else {
                        if (cols != 0 && rows != 0) {
                            for (m = 0; (m < rows) & (ret == 1); m++) {
                                for (j = 0; (j < cols) & (ret == 1); j++) {
                                    if (GCFStrArray_Add((*items)[k].fields, res[cols * (m + 1) + j]) != 0)
                                        ret = 8;
                                }
                                (*items)[k].id = StarRec_PAL_atoi32(tres[tcols * (i + 1)]);
                                k++;
                            }
                        }
                        Unidb_FreeTable(res);
                    }
                }
            }
        }
        if (tres != 0)
            Unidb_FreeTable(tres);
        if (ret != 1) {
            if (*items != 0) {
                for (i = 0; i < total; i++) {
                    if ((*items)[i].fields != 0)
                        GCFStrArray_DeInit(&(*items)[i].fields);
                }
                internStarRec_PAL_free(*items);
                *items = 0;
            }
            *count = 0;
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    if (sql != 0)
        dynstring_deInit(&sql);
    return ret;
}
