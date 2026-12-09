/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-delete-null-pointer-checks --param max-cse-path-length=2 */
struct ObjectAccessCore {
    void *db;
    void *f4;
    void *mutex;
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
void ObjectAccessCore_LogError(struct ObjectAccessCore *core, const char *err) __asm__("FUN_080794b0");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
int Unidb_Exec(void *db, const char *sql, char **err) __asm__("FUN_080b46d4");
char *Unidb_Quote(const char *s) __asm__("FUN_080b4e64");
void Unidb_Free(char *p) __asm__("FUN_080b455c");
int Unidb_LastInsertRowid(void *db) __asm__("FUN_080b4c08");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

extern const char oa_emptySql[] __asm__("d_082815ab+1");
extern const char oa_sqlInsertDevGroup[] __asm__("s_082817ac");
extern const char oa_sqlDevGroupByRowid[] __asm__("s_082817dc");

int ObjectAccessCore_DevGroup_Add(struct ObjectAccessCore *core, const char *name, int *id) __asm__("FUN_08073f64");

int ObjectAccessCore_DevGroup_Add(struct ObjectAccessCore *core, const char *name, int *id)
{
    char sql[512];
    int ret = 1;
    char *err;
    int cols;
    char **res;
    int rows;
    char *q;

    err = 0;
    q = 0;
    sql[0] = oa_emptySql[0];
    memset(sql + 1, 0, sizeof(sql) - 1);
    res = 0;
    rows = 0;
    cols = 0;
    if (core == 0)
        ret = 4;
    else if (name == 0)
        ret = 4;
    else if (id == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (StarRec_PAL_strlen(name) > 63)
        ret = 4;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        q = Unidb_Quote(name);
        StarRec_PAL_sprintf(sql, oa_sqlInsertDevGroup, q);
        if (Unidb_Exec(core->db, sql, &err) != 0) {
            ObjectAccessCore_LogError(core, err);
            ret = 8;
            ObjectAccessCore_FreeResult(&err);
        } else {
            StarRec_PAL_sprintf(sql, oa_sqlDevGroupByRowid, Unidb_LastInsertRowid(core ? core->db : 0));
            if (Unidb_GetTable(core ? core->db : 0, sql, &res, &rows, &cols, &err) != 0) {
                ObjectAccessCore_LogError(core, err);
                ret = 8;
                ObjectAccessCore_FreeResult(&err);
            } else if (rows == 1 && cols == 1)
                *id = StarRec_PAL_atoi32(res[1]);
            else
                ret = 7;
            Unidb_FreeTable(res);
        }
        Unidb_Free(q);
        if (StarRec_PAL_MutexSignal(core ? core->mutex : 0) != 0)
            ret = 7;
    }
    return ret;
}
