/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ObjectAccessCore {
    void *db;
    void *f4;
    void *mutex;
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

extern const char oa_emptySql[] __asm__("d_0828311e+2");
extern const char oa_sqlObjTypeName[] __asm__("s_08283480");

int ObjectAccessCore_ObjType_GetName(struct ObjectAccessCore *core, int id, char *name, unsigned int size)
    __asm__("FUN_08076cf8");

int ObjectAccessCore_ObjType_GetName(struct ObjectAccessCore *core, int id, char *name, unsigned int size)
{
    char sql[512];
    int ret = 1;
    int cols;
    char *err;
    char **res;
    int rows;

    err = 0;
    res = 0;
    rows = 0;
    cols = 0;
    sql[0] = oa_emptySql[0];
    memset(sql + 1, 0, sizeof(sql) - 1);
    if (core == 0)
        ret = 4;
    else if (name == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        StarRec_PAL_sprintf(sql, oa_sqlObjTypeName, id);
        if (Unidb_GetTable(core->db, sql, &res, &rows, &cols, &err) != 0) {
            ret = 8;
            ObjectAccessCore_FreeResult(&err);
        } else {
            if (cols == 1 && rows == 1) {
                if (size <= StarRec_PAL_strlen(res[1]))
                    ret = 6;
                else
                    StarRec_PAL_strcpy(name, res[cols]);
            } else
                ret = 7;
            Unidb_FreeTable(res);
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
