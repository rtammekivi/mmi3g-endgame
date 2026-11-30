/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ObjectAccessCore {
    void *db;
    void *f4;
    void *mutex;
};

struct ObjectAccessDevProp {
    int id;
    int device;
    char name[64];
    char value[64];
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
char *Unidb_Quote(const char *s) __asm__("FUN_080b4e64");
void Unidb_Free(char *p) __asm__("FUN_080b455c");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

extern const char oa_emptySql[] __asm__("d_08281e92+2");
extern const char oa_sqlDevPropGet[] __asm__("s_08282524");

int ObjectAccessCore_DevProp_Get(struct ObjectAccessCore *core, struct ObjectAccessDevProp *p) __asm__("FUN_08075688");

int ObjectAccessCore_DevProp_Get(struct ObjectAccessCore *core, struct ObjectAccessDevProp *p)
{
    char sql[512];
    int ret = 1;
    int cols;
    char *err;
    char **res;
    int rows;
    char *q;

    rows = 0;
    cols = 0;
    res = 0;
    err = 0;
    sql[0] = oa_emptySql[0];
    memset(sql + 1, 0, sizeof(sql) - 1);
    if (core == 0)
        ret = 4;
    else if (p == 0)
        ret = 4;
    else if (StarRec_PAL_strlen(p->name) == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        q = Unidb_Quote(p->name);
        StarRec_PAL_sprintf(sql, oa_sqlDevPropGet, p->device, q);
        if (Unidb_GetTable(core->db, sql, &res, &rows, &cols, &err) != 0) {
            ret = 8;
            ObjectAccessCore_FreeResult(&err);
        } else if (rows == 1 && cols == 1)
            StarRec_PAL_strcpy(p->value, res[1]);
        else
            ret = 10;
        Unidb_Free(q);
        Unidb_FreeTable(res);
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
