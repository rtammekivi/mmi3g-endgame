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

extern const char oa_emptySql[] __asm__("d_0828195b+1");
extern const char oa_sqlDeviceIDs[] __asm__("s_08281c74");

int ObjectAccessCore_Device_GetIDs(struct ObjectAccessCore *core, int group, int *ids, int *count)
    __asm__("FUN_08074900");

int ObjectAccessCore_Device_GetIDs(struct ObjectAccessCore *core, int group, int *ids, int *count)
{
    char sql[512];
    char **res = 0;
    int ret = 4;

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
        StarRec_PAL_sprintf(sql, oa_sqlDeviceIDs, group);
        ret = ObjectAccessCore_QueryTable(core, sql, &res, count);
        if (ret == 1) {
            if (*count > 0)
                ret = ObjectAccessCore_GetIDs(core, res, *count, ids);
            Unidb_FreeTable(res);
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
