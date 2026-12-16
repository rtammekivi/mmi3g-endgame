/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ObjectAccessCore {
    void *db;
    void *f4;
    void *mutex;
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
int Unidb_LastInsertRowid(void *db) __asm__("FUN_080b4c08");
int Unidb_Prepare(void *db, const char *sql, int n, void **stmt, const char **tail) __asm__("FUN_080b4c88");
int Unidb_BindBlob(void *stmt, int i, const void *p, int n, void (*del)(void *)) __asm__("FUN_080b4cf4");
int Unidb_Step(void *stmt) __asm__("FUN_080b4d80");
int Unidb_Finalize(void *stmt) __asm__("FUN_080b4dac");
int Unidb_Reset(void *stmt) __asm__("FUN_080b4dd8");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

extern const char oa_emptySql[] __asm__("d_082e2380");
extern const char oa_sqlObjectCount[] __asm__("s_082e2580");
extern const char oa_sqlInsertBlob[] __asm__("s_082e25b4");
extern const char oa_sqlBlobByRowid[] __asm__("s_082e25f8");

int ObjectAccessCore_Blob_Add(struct ObjectAccessCore *core, int objectId, int type, const void *data, int dataLen,
                              int *const itemId) __asm__("FUN_080c0ddc");

int ObjectAccessCore_Blob_Add(struct ObjectAccessCore *core, int objectId, int type, const void *data, int dataLen,
                              int *const itemId)
{
    char sql[512];
    int cols;
    char *err = 0;
    char **res;
    int rows;
    const char *tail;
    void *stmt;
    int ret = 1;
    int rowid;

    sql[0] = oa_emptySql[0];
    memset(sql + 1, 0, sizeof(sql) - 1);
    res = 0;
    rows = 0;
    cols = 0;
    rowid = 0;
    stmt = 0;
    tail = 0;
    if (core == 0)
        ret = 4;
    else if (data == 0)
        ret = 4;
    else if (itemId == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        StarRec_PAL_sprintf(sql, oa_sqlObjectCount, objectId);
        if (Unidb_GetTable(core->db, sql, &res, &rows, &cols, &err) != 0) {
            ret = 8;
            ObjectAccessCore_FreeResult(&err);
        } else if (rows == 1 && cols == 1) {
            if (StarRec_PAL_atoi32(res[1]) == 0)
                ret = 8;
        } else
            ret = 8;
        Unidb_FreeTable(res);
        if (ret == 1) {
            StarRec_PAL_sprintf(sql, oa_sqlInsertBlob, objectId, type);
            if (Unidb_Prepare(core->db, sql, StarRec_PAL_strlen(sql), &stmt, &tail) != 0) {
                ret = 7;
                ObjectAccessCore_FreeResult(&err);
            } else if (Unidb_BindBlob(stmt, 1, data, dataLen, (void (*)(void *))-1) != 0) {
                ret = 7;
                ObjectAccessCore_FreeResult(&err);
            } else if (Unidb_Step(stmt) != 101) {
                ret = 7;
                ObjectAccessCore_FreeResult(&err);
            } else {
                __asm__ __volatile__ ("" : "=z" (rowid));
                rowid = Unidb_LastInsertRowid(core->db);
                if (Unidb_Reset(stmt) != 0) {
                    ret = 7;
                    ObjectAccessCore_FreeResult(&err);
                }
            }
            if (Unidb_Finalize(stmt) != 0) {
                ret = 7;
                ObjectAccessCore_FreeResult(&err);
            }
            if (ret == 1) {
                StarRec_PAL_sprintf(sql, oa_sqlBlobByRowid, rowid);
                res = 0;
                if (Unidb_GetTable(core->db, sql, &res, &rows, &cols, &err) != 0) {
                    ret = 8;
                    ObjectAccessCore_FreeResult(&err);
                } else {
                    if (rows == 1 && cols == 1)
                        *itemId = StarRec_PAL_atoi32(res[1]);
                    else
                        ret = 7;
                }
                Unidb_FreeTable(res);
            }
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
