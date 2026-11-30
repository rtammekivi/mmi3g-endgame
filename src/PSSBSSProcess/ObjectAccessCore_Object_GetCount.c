/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ObjectAccessCore {
    void *db;
    void *f4;
    void *mutex;
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int ObjectAccessCore_Device_IsExisting(struct ObjectAccessCore *core, int id) __asm__("FUN_08074aa0");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

extern const char oa_emptySql[] __asm__("d_0828258d+3");
extern const char oa_sqlObjectCount[] __asm__("s_08282790");

int ObjectAccessCore_Object_GetCount(struct ObjectAccessCore *core, int device, int type, int *count)
    __asm__("FUN_080757e4");

int ObjectAccessCore_Object_GetCount(struct ObjectAccessCore *core, int device, int type, int *count)
{
    char sql[512];
    int ret;
    int cols;
    char *err;
    char **res;
    int rows;

    rows = 0;
    cols = 0;
    res = 0;
    err = 0;
    sql[0] = oa_emptySql[0];
    memset(sql + 1, 0, sizeof(sql) - 1);
    if (core == 0)
        ret = 4;
    else if (count == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        ret = ObjectAccessCore_Device_IsExisting(core, device);
        if (ret == 1) {
            StarRec_PAL_sprintf(sql, oa_sqlObjectCount, device, type);
            if (Unidb_GetTable(core->db, sql, &res, &rows, &cols, &err) != 0) {
                ret = 8;
                ObjectAccessCore_FreeResult(&err);
            } else {
                if (rows == 1 && cols == 1)
                    *count = StarRec_PAL_atoi32(res[1]);
                else
                    ret = 8;
                Unidb_FreeTable(res);
            }
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
