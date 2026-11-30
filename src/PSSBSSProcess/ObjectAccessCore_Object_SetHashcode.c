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

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_getRealTime(struct StarRecRealTime *t) __asm__("FUN_08047c9c");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int Unidb_Exec(void *db, const char *sql, char **err) __asm__("FUN_080b46d4");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

extern const char oa_emptySql[] __asm__("d_0828258d+3");
extern const char oa_sqlObjectSetHashNow[] __asm__("s_08282988");
extern const char oa_sqlObjectSetHash[] __asm__("s_082829e8");

int ObjectAccessCore_Object_SetHashcode(struct ObjectAccessCore *core, int object, int hashcode, const char *timestamp)
    __asm__("FUN_08075c50");

int ObjectAccessCore_Object_SetHashcode(struct ObjectAccessCore *core, int object, int hashcode, const char *timestamp)
{
    char sql[512];
    struct StarRecRealTime t;
    char *err = 0;
    int ret = 1;

    sql[0] = oa_emptySql[0];
    memset(sql + 1, 0, sizeof(sql) - 1);
    if (core == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        if (timestamp == 0) {
            if (StarRec_PAL_getRealTime(&t) != 0)
                ret = 7;
            else {
                if (t.year < 1900)
                    t.year += 1900;
                StarRec_PAL_sprintf(sql, oa_sqlObjectSetHashNow, hashcode, t.year, t.month, t.day, t.hour, t.min,
                                    t.sec, object);
            }
        } else if (StarRec_PAL_strlen(timestamp) > 19)
            ret = 4;
        else
            StarRec_PAL_sprintf(sql, oa_sqlObjectSetHash, hashcode, timestamp, object);
        if (ret == 1) {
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
