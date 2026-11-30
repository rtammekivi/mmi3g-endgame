/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ObjectAccessCore {
    void *db;
    void *f4;
    void *mutex;
};

struct ObjectAccessObject {
    int id;
    int device;
    int type;
    int hashcode;
    char timestamp[20];
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

extern const char oa_emptySql[] __asm__("d_0828258d+3");
extern const char oa_sqlObjectGet[] __asm__("s_08282a2c");

int ObjectAccessCore_Object_Get(struct ObjectAccessCore *core, struct ObjectAccessObject *o) __asm__("FUN_08075d94");

int ObjectAccessCore_Object_Get(struct ObjectAccessCore *core, struct ObjectAccessObject *o)
{
    char sql[512];
    int ret = 1;
    int cols;
    char *err;
    char **res;
    int rows;

    err = 0;
    rows = 0;
    res = 0;
    cols = 0;
    sql[0] = oa_emptySql[0];
    memset(sql + 1, 0, sizeof(sql) - 1);
    if (core == 0)
        ret = 4;
    else if (o == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        StarRec_PAL_sprintf(sql, oa_sqlObjectGet, o->id);
        if (Unidb_GetTable(core->db, sql, &res, &rows, &cols, &err) != 0) {
            ret = 8;
            ObjectAccessCore_FreeResult(&err);
        } else {
            if (cols == 4 && rows == 1) {
                if (StarRec_PAL_strlen(res[7]) > 19)
                    ret = 6;
                else {
                    o->device = StarRec_PAL_atoi32(res[cols]);
                    o->type = StarRec_PAL_atoi32(res[cols + 1]);
                    o->hashcode = StarRec_PAL_atoi32(res[cols + 2]);
                    StarRec_PAL_strcpy(o->timestamp, res[cols + 3]);
                }
            } else
                ret = 8;
            Unidb_FreeTable(res);
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
