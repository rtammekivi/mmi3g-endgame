/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ObjectAccessCore {
    void *db;
    void *f4;
    void *mutex;
};

struct StarRecRealTime {
    unsigned int sec;
    unsigned int min;
    unsigned int hour;
    unsigned int day;
    unsigned int month;
    unsigned int year;
    unsigned int weekday;
};

struct OA_Device {
    int id;
    int f4;
    char name[64];
    char timestamp[20];
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_getRealTime(struct StarRecRealTime *t) __asm__("FUN_08047c9c");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int Unidb_Exec(void *db, const char *sql, char **err) __asm__("FUN_080b46d4");
long long Unidb_LastInsertRowid(void *db) __asm__("FUN_080b4c08");
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
char *Unidb_Quote(const char *s) __asm__("FUN_080b4e64");
void Unidb_Free(char *p) __asm__("FUN_080b455c");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");
int ObjectAccessCore_DevGroup_IsExisting(struct ObjectAccessCore *core, int id) __asm__("FUN_08074244");

extern const char oa_emptySql[] __asm__("d_0828195b+1");
extern const char oa_sqlDeviceInsertNow[] __asm__("s_08281b90");
extern const char oa_sqlDeviceInsert[] __asm__("s_08281bf8");
extern const char oa_sqlDeviceByRowid[] __asm__("s_08281c44");

int ObjectAccessCore_Device_Add(struct ObjectAccessCore *core, int group, struct OA_Device *dev)
    __asm__("FUN_08074674");

int ObjectAccessCore_Device_Add(struct ObjectAccessCore *core, int group, struct OA_Device *dev)
{
    char sql[512];
    struct StarRecRealTime t;
    char *err = 0;
    int cols;
    char **res;
    int rows;
    int ret;
    int rowid;
    char *q = 0;

    sql[0] = oa_emptySql[0];
    memset(sql + 1, 0, sizeof(sql) - 1);
    res = 0;
    rows = 0;
    cols = 0;
    rowid = 0;
    if (core == 0)
        ret = 4;
    else if (dev == 0)
        ret = 4;
    else if (StarRec_PAL_strlen(dev->name) > 63)
        ret = 4;
    else if (StarRec_PAL_strlen(dev->timestamp) > 19)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        ret = ObjectAccessCore_DevGroup_IsExisting(core, group);
        if (ret == 10)
            ret = 4;
        else if (ret == 1) {
            q = Unidb_Quote(dev->name);
            if (StarRec_PAL_strlen(dev->timestamp) == 0) {
                if (StarRec_PAL_getRealTime(&t) != 0)
                    ret = 7;
                else {
                    if (t.year < 1900)
                        t.year += 1900;
                    StarRec_PAL_sprintf(sql, oa_sqlDeviceInsertNow, group, q, t.year, t.month, t.day, t.hour, t.min,
                                        t.sec);
                }
            } else
                StarRec_PAL_sprintf(sql, oa_sqlDeviceInsert, group, q, dev->timestamp);
            if (ret == 1) {
                if (Unidb_Exec(core->db, sql, &err) != 0) {
                    ret = 8;
                    ObjectAccessCore_FreeResult(&err);
                } else
                    rowid = Unidb_LastInsertRowid(core->db);
            }
            Unidb_Free(q);
        }
        if (ret == 1) {
            StarRec_PAL_sprintf(sql, oa_sqlDeviceByRowid, rowid);
            res = 0;
            if (Unidb_GetTable(core->db, sql, &res, &rows, &cols, &err) != 0) {
                ret = 8;
                ObjectAccessCore_FreeResult(&err);
            } else if (rows == 1 && cols == 1)
                dev->id = StarRec_PAL_atoi32(res[1]);
            else
                ret = 7;
            Unidb_FreeTable(res);
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
