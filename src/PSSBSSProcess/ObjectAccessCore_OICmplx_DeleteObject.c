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
int Unidb_Exec(void *db, const char *sql, char **err) __asm__("FUN_080b46d4");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");
int ObjectAccessCore_Object_IsExisting(struct ObjectAccessCore *core, int id) __asm__("FUN_08076058");
int ObjectAccessCore_CmplxType_GetName(struct ObjectAccessCore *core, int id, dynstring_t *name)
    __asm__("FUN_08077004");

extern const char oa_sqlCmplxDeleteObject[] __asm__("s_08283bb8");

int ObjectAccessCore_OICmplx_DeleteObject(struct ObjectAccessCore *core, int object, int type) __asm__("FUN_08078e28");

int ObjectAccessCore_OICmplx_DeleteObject(struct ObjectAccessCore *core, int object, int type)
{
    int ret;
    dynstring_t *sql;
    dynstring_t *name;
    char *err;

    err = 0;
    sql = 0;
    name = 0;
    if (core == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (dynstring_init(&sql) != 0)
        ret = 8;
    else if (dynstring_init(&name) != 0)
        ret = 8;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        ret = ObjectAccessCore_Object_IsExisting(core, object);
        if (ret == 1)
            ret = ObjectAccessCore_CmplxType_GetName(core, type, name);
        if (ret == 10)
            ret = 4;
        if (ret == 1) {
            if (dynstring_sprintf(sql, oa_sqlCmplxDeleteObject, name ? name->buf : 0, object) != 0)
                ret = 7;
            else if (Unidb_Exec(core->db, sql ? sql->buf : 0, &err) != 0) {
                ret = 8;
                ObjectAccessCore_FreeResult(&err);
            }
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    if (name != 0)
        dynstring_deInit(&name);
    if (sql != 0)
        dynstring_deInit(&sql);
    return ret;
}
