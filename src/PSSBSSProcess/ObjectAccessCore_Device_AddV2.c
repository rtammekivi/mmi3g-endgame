/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ObjectAccessCore {
    void *db;
    void *f4;
    void *mutex;
};

struct OA_DevProp {
    int id;
    int device;
    char name[64];
    char value[64];
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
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

int ObjectAccessCore_Device_IsExisting(struct ObjectAccessCore *core, int id) __asm__("FUN_08074aa0");

extern const char oa_emptySql[] __asm__("d_08281e92+2");
extern const char oa_sqlDevPropCount[] __asm__("s_082820d0");
extern const char oa_sqlDevPropInsert[] __asm__("s_0828212c");
extern const char oa_sqlDevPropByRowid[] __asm__("s_08282198");

int ObjectAccessCore_Device_AddV2(struct ObjectAccessCore *core, struct OA_DevProp *p) __asm__("FUN_0807514c");

int ObjectAccessCore_Device_AddV2(struct ObjectAccessCore *core, struct OA_DevProp *p)
{
    char sql[512];
    int cols;
    char *err = 0;
    char **res;
    int rows;
    int ret;
    int rowid;
    char *q;
    char *v = 0;

    sql[0] = oa_emptySql[0];
    memset(sql + 1, 0, sizeof(sql) - 1);
    res = 0;
    rows = 0;
    cols = 0;
    rowid = 0;
    if (core == 0)
        ret = 4;
    else if (p == 0)
        ret = 4;
    else if (StarRec_PAL_strlen(p->name) > 63)
        ret = 4;
    else if (StarRec_PAL_strlen(p->value) > 63)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        ret = ObjectAccessCore_Device_IsExisting(core, p->device);
        if (ret == 1) {
            q = Unidb_Quote(p->name);
            StarRec_PAL_sprintf(sql, oa_sqlDevPropCount, p->device, q);
            if (Unidb_GetTable(core->db, sql, &res, &rows, &cols, &err) != 0) {
                ret = 8;
                ObjectAccessCore_FreeResult(&err);
            } else {
                if (rows == 1 && cols == 1) {
                    if (StarRec_PAL_atoi32(res[1]) != 0)
                        ret = 8;
                } else
                    ret = 8;
                Unidb_FreeTable(res);
            }
            Unidb_Free(q);
        }
        if (ret == 1) {
            q = Unidb_Quote(p->name);
            v = Unidb_Quote(p->value);
            StarRec_PAL_sprintf(sql, oa_sqlDevPropInsert, p->device, q, v);
            if (Unidb_Exec(core->db, sql, &err) != 0) {
                ret = 8;
                ObjectAccessCore_FreeResult(&err);
            } else
                rowid = Unidb_LastInsertRowid(core->db);
            Unidb_Free(q);
            Unidb_Free(v);
            if (ret == 1) {
                StarRec_PAL_sprintf(sql, oa_sqlDevPropByRowid, rowid);
                res = 0;
                if (Unidb_GetTable(core->db, sql, &res, &rows, &cols, &err) != 0) {
                    ret = 8;
                    ObjectAccessCore_FreeResult(&err);
                } else {
                    if (rows == 1 && cols == 1)
                        p->id = StarRec_PAL_atoi32(res[1]);
                    else
                        ret = 7;
                    Unidb_FreeTable(res);
                }
            }
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
