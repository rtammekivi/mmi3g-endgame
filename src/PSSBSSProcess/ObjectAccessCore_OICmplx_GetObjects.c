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
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
void StarRec_PAL_free(void *p) __asm__("FUN_08047b30");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

extern const char oa_sqlCmplxTypeName[] __asm__("s_0828357c");
extern const char oa_sqlOICmplxObjectsFiltered[] __asm__("s_08283a38");
extern const char oa_sqlOICmplxObjects[] __asm__("s_08283abc");

int ObjectAccessCore_OICmplx_GetObjects(struct ObjectAccessCore *core, int device, int type, const char *filter, int **objs,
                                        int **items, int *count) __asm__("FUN_0807821c");

int ObjectAccessCore_OICmplx_GetObjects(struct ObjectAccessCore *core, int device, int type, const char *filter,
                                        int **const objs, int **const items, int *const count)
{
    dynstring_t *sql;
    int cols;
    char *err;
    char **res;
    int rows;
    dynstring_t *name;
    register int ret __asm__ ("r11") = 1;
    int r;
    int x;
    int i;

    err = 0;
    res = 0;
    sql = 0;
    name = 0;
    rows = 0;
    cols = 0;
    if (core == 0)
        ret = 4;
    else if (objs == 0)
        ret = 4;
    else if (*objs != 0)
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
        if (dynstring_sprintf(sql, oa_sqlCmplxTypeName, type) != 0)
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
            if (filter != 0)
                r = dynstring_sprintf(sql, oa_sqlOICmplxObjectsFiltered, name ? name->buf : 0, device, filter);
            else
                r = dynstring_sprintf(sql, oa_sqlOICmplxObjects, name ? name->buf : 0, device);
            if (r != 0)
                ret = 8;
        }
        if (ret == 1) {
            if ((x = Unidb_GetTable(core->db, sql ? sql->buf : 0, &res, &rows, &cols, &err)) != 0) {
                ret = 8;
                ObjectAccessCore_FreeResult(&err);
            } else {
                if (cols == 2) {
                    *count = rows;
                    if (rows > 0) {
                        *objs = internStarRec_PAL_calloc(rows, sizeof(int));
                        *items = internStarRec_PAL_calloc(rows, sizeof(int));
                        if (*objs == 0 || *items == 0) {
                            if (*objs != 0) {
                                StarRec_PAL_free(*objs);
                                *objs = 0;
                            }
                            if (*items != 0) {
                                StarRec_PAL_free(*items);
                                *items = 0;
                            }
                            ret = 6;
                        } else {
                            StarRec_PAL_memset(*objs, 0, rows * sizeof(int));
                            StarRec_PAL_memset(*items, 0, rows * sizeof(int));
                            for (i = 0; i < rows; i++) {
                                (*objs)[i] = StarRec_PAL_atoi32(res[cols * (i + 1)]);
                                (*items)[i] = StarRec_PAL_atoi32(res[cols * (i + 1) + 1]);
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
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    if (sql != 0)
        dynstring_deInit(&sql);
    if (name != 0)
        dynstring_deInit(&name);
    return ret;
}
