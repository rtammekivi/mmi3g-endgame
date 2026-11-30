/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OACore {
    void *db;
    int state;
    void *lock;
    char pad0c[0x1c - 0x0c];
    void (*notify)(void *ctx, int type, const char *msg);
    void *ctx;
};

struct OAVersion {
    int major;
    int minor;
    int revision;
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

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int Unidb_ObjectExists(void *db, const char *name, int type) __asm__("FUN_080b47bc");
int Unidb_Exec(void *db, const char *sql, char **err) __asm__("FUN_080b46d4");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");
void ObjectAccessCore_SetError(struct OACore *db, const char *msg) __asm__("FUN_080794b0");
int prvObjectAccessCore_Transaction(struct OACore *db, const char *name, unsigned int how) __asm__("FUN_080795f4");
int sPrvObjectAccessCore_CheckVersion(struct OACore *db, const struct OAVersion ver) __asm__("FUN_08079360");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_getRealTime(struct StarRecRealTime *t) __asm__("FUN_08047c9c");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");

extern const char s_empty[] __asm__("d_08286430");
extern const char s_sysTable[] __asm__("s_08286784");
extern const char s_createDatabase[] __asm__("s_0828679c");
extern const char s_createSysTable[] __asm__("s_08283c54");
extern const char s_mutexWaitFailed[] __asm__("s_082867b0");
extern const char s_insertVersion[] __asm__("s_08286804");
extern const char s_created[] __asm__("s_082868a0");

int sPrvObjectAccessCore_InsertVersion(struct OACore *db, const struct OAVersion ver) __asm__("FUN_080797fc");

int sPrvObjectAccessCore_InsertVersion(struct OACore *db, const struct OAVersion ver)
{
    int ret = 4;
    char *err = 0;

    if (db == 0)
        ;
    else if (Unidb_ObjectExists(db->db, s_sysTable, 0) != 103) {
        ret = prvObjectAccessCore_Transaction(db, s_createDatabase, 0);
        if (ret == 1) {
            if (Unidb_Exec(db->db, s_createSysTable, &err) != 0) {
                ObjectAccessCore_FreeResult(&err);
                ret = 8;
                prvObjectAccessCore_Transaction(db, s_createDatabase, 2);
            } else {
                int res = 1;
                char *err2 = 0;
                char sql[512];
                struct StarRecRealTime t;

                sql[0] = s_empty[0];
                memset(sql + 1, 0, 511);
                if (StarRec_PAL_MutexWait(db->lock) != 0) {
                    ObjectAccessCore_SetError(db, s_mutexWaitFailed);
                    res = 7;
                } else {
                    if (StarRec_PAL_getRealTime(&t) != 0)
                        res = 7;
                    else {
                        if (t.year < 1900)
                            t.year += 1900;
                        StarRec_PAL_sprintf(sql, s_insertVersion, ver.major, ver.minor, ver.revision, t.year, t.month,
                                            t.day, t.hour, t.min, t.sec);
                        if (Unidb_Exec(db->db, sql, &err2) != 0) {
                            res = 8;
                            ObjectAccessCore_FreeResult(&err2);
                        }
                    }
                    if (StarRec_PAL_MutexSignal(db->lock) != 0)
                        res = 7;
                }
                ret = res;
                if (ret != 1)
                    prvObjectAccessCore_Transaction(db, s_createDatabase, 2);
                else {
                    ret = prvObjectAccessCore_Transaction(db, s_createDatabase, 1);
                    if (db->notify != 0)
                        db->notify(db->ctx, 0, s_created);
                }
            }
        }
    } else
        ret = sPrvObjectAccessCore_CheckVersion(db, ver);
    return ret;
}
