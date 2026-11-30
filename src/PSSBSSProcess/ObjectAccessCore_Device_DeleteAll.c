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
int Unidb_Exec(void *db, const char *sql, char **err) __asm__("FUN_080b46d4");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");
int ObjectAccessCore_DevGroup_IsExisting(struct ObjectAccessCore *core, int id) __asm__("FUN_08074244");

extern const char oa_emptySql[] __asm__("d_0828195b+1");
extern const char oa_sqlDeviceDeleteAll[] __asm__("s_08281cac");

int ObjectAccessCore_Device_DeleteAll(struct ObjectAccessCore *core, int id) __asm__("FUN_080749dc");

int ObjectAccessCore_Device_DeleteAll(struct ObjectAccessCore *core, int id)
{
    char sql[512];
    char *err = 0;
    int ret = 4;

    sql[0] = oa_emptySql[0];
    memset(sql + 1, 0, sizeof(sql) - 1);
    if (core == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        ret = ObjectAccessCore_DevGroup_IsExisting(core, id);
        if (ret == 1) {
            StarRec_PAL_sprintf(sql, oa_sqlDeviceDeleteAll, id);
            if (Unidb_Exec(core->db, sql, &err) != 0) {
                ret = 8;
                ObjectAccessCore_FreeResult(&err);
            }
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
