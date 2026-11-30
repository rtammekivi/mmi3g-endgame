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
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

extern const char oa_sqlCmplxTypeName[] __asm__("s_0828357c");

int ObjectAccessCore_CmplxType_GetName(struct ObjectAccessCore *core, int id, dynstring_t *name)
    __asm__("FUN_08077004");

int ObjectAccessCore_CmplxType_GetName(struct ObjectAccessCore *core, int id, dynstring_t *name)
{
    int ret = 1;
    dynstring_t *ds;
    int cols;
    char *err;
    char **res;
    int rows;

    err = 0;
    res = 0;
    ds = 0;
    rows = 0;
    cols = 0;
    if (core == 0)
        ret = 4;
    else if (name == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (dynstring_init(&ds) != 0)
        ret = 8;
    else if (dynstring_sprintf(ds, oa_sqlCmplxTypeName, id) != 0)
        ret = 7;
    else {
        if (Unidb_GetTable(core->db, ds ? ds->buf : 0, &res, &rows, &cols, &err) != 0) {
            ret = 8;
            ObjectAccessCore_FreeResult(&err);
        } else {
            if (cols == 1 && rows == 1) {
                if (dynstring_sprintf(name, res[1]) != 0)
                    ret = 8;
            } else
                ret = 10;
            Unidb_FreeTable(res);
        }
    }
    if (ds != 0)
        dynstring_deInit(&ds);
    return ret;
}
