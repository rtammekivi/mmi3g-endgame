/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ObjectAccessCore {
    void *db;
    void *f4;
    void *mutex;
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
int ObjectAccessCore_QueryTable(struct ObjectAccessCore *core, const char *sql, char ***res, int *rows)
    __asm__("FUN_08079aac");
int ObjectAccessCore_GetIDs(struct ObjectAccessCore *core, char **res, int rows, int *ids) __asm__("FUN_08079b48");
int ObjectAccessCore_Device_IsExisting(struct ObjectAccessCore *core, int id) __asm__("FUN_08074aa0");

extern const char oa_emptySql[] __asm__("d_0828258d+3");
extern const char oa_sqlObjectIDs[] __asm__("s_0828290c");

int ObjectAccessCore_Object_GetIDs(struct ObjectAccessCore *core, int device, int type, int *ids, int *count)
    __asm__("FUN_08075b54");

int ObjectAccessCore_Object_GetIDs(struct ObjectAccessCore *core, int device, int type, int *ids, int *count)
{
    char sql[512];
    char **res = 0;
    int ret;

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
            StarRec_PAL_sprintf(sql, oa_sqlObjectIDs, device, type);
            ret = ObjectAccessCore_QueryTable(core, sql, &res, count);
            if (ret == 1) {
                if (*count > 0)
                    ret = ObjectAccessCore_GetIDs(core, res, *count, ids);
                Unidb_FreeTable(res);
            }
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
