/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ObjectAccessCore {
    void *db;
    void *f4;
    void *mutex;
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
char *Unidb_Quote(const char *s) __asm__("FUN_080b4e64");
void Unidb_Free(char *p) __asm__("FUN_080b455c");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

extern const char oa_emptySql[] __asm__("d_082815ab+1");
extern const char oa_sqlDevGroupID[] __asm__("s_08281924");

int ObjectAccessCore_DevGroup_GetID(struct ObjectAccessCore *core, const char *name, int *id)
    __asm__("FUN_080743f8");

int ObjectAccessCore_DevGroup_GetID(struct ObjectAccessCore *core, const char *name, int *id)
{
    char sql[512];
    int ret = 1;
    int cols;
    char *err;
    char **res;
    int rows;
    char *q;

    err = 0;
    res = 0;
    rows = 0;
    cols = 0;
    sql[0] = oa_emptySql[0];
    memset(sql + 1, 0, sizeof(sql) - 1);
    if (core == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (name == 0)
        ret = 4;
    else if (id == 0)
        ret = 4;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        q = Unidb_Quote(name);
        StarRec_PAL_sprintf(sql, oa_sqlDevGroupID, name);
        if (Unidb_GetTable(core->db, sql, &res, &rows, &cols, &err) != 0) {
            ret = 8;
            ObjectAccessCore_FreeResult(&err);
        } else {
            if (rows == 1 && cols == 1)
                *id = StarRec_PAL_atoi32(res[1]);
            else
                ret = 10;
            Unidb_FreeTable(res);
        }
        Unidb_Free(q);
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
