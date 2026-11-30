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

struct OA_Object {
    int id;
    int device;
    int type;
    int hashcode;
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
int Unidb_LastInsertRowid(void *db) __asm__("FUN_080b4c08");
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");
int ObjectAccessCore_Device_IsExisting(struct ObjectAccessCore *core, int id) __asm__("FUN_08074aa0");
int ObjectAccessCore_ObjType_IsExisting(struct ObjectAccessCore *core, int id) __asm__("FUN_08076f98");

extern const char oa_emptySql[] __asm__("d_0828258d+3");
extern const char oa_sqlObjectInsertNow[] __asm__("s_082827dc");
extern const char oa_sqlObjectInsert[] __asm__("s_08282850");
extern const char oa_sqlObjectByRowid[] __asm__("s_082828dc");

int ObjectAccessCore_Object_Add(struct ObjectAccessCore *core, struct OA_Object *obj) __asm__("FUN_08075924");

int ObjectAccessCore_Object_Add(struct ObjectAccessCore *core, struct OA_Object *obj)
{
    char sql[512];
    struct StarRecRealTime t;
    char *err = 0;
    int cols;
    char **res;
    int rows;
    int ret;

    sql[0] = oa_emptySql[0];
    memset(sql + 1, 0, sizeof(sql) - 1);
    res = 0;
    rows = 0;
    cols = 0;
    if (core == 0)
        ret = 4;
    else if (obj == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        ret = ObjectAccessCore_ObjType_IsExisting(core, obj->type);
        if (ret == 1) {
            ret = ObjectAccessCore_Device_IsExisting(core, obj->device);
            if (ret == 1) {
                if (StarRec_PAL_strlen(obj->timestamp) == 0) {
                    if (StarRec_PAL_getRealTime(&t) != 0)
                        ret = 7;
                    else {
                        if (t.year < 1900)
                            t.year += 1900;
                        StarRec_PAL_sprintf(sql, oa_sqlObjectInsertNow, obj->device, obj->type, obj->hashcode,
                                            t.year, t.month, t.day, t.hour, t.min, t.sec);
                    }
                } else
                    StarRec_PAL_sprintf(sql, oa_sqlObjectInsert, obj->device, obj->type, obj->hashcode,
                                        obj->timestamp);
                if (ret == 1) {
                    if (Unidb_Exec(core->db, sql, &err) != 0) {
                        ret = 8;
                        ObjectAccessCore_FreeResult(&err);
                    } else {
                        StarRec_PAL_sprintf(sql, oa_sqlObjectByRowid, Unidb_LastInsertRowid(core->db));
                        if (Unidb_GetTable(core->db, sql, &res, &rows, &cols, &err) != 0) {
                            ret = 8;
                            ObjectAccessCore_FreeResult(&err);
                        } else if (rows == 1)
                            obj->id = StarRec_PAL_atoi32(res[cols]);
                        else
                            ret = 7;
                        Unidb_FreeTable(res);
                    }
                }
            }
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
