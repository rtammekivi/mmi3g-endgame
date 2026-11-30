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
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
int Unidb_Exec(void *db, const char *sql, char **err) __asm__("FUN_080b46d4");
char *Unidb_Quote(const char *s) __asm__("FUN_080b4e64");
void Unidb_Free(char *p) __asm__("FUN_080b455c");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

extern const char oa_emptySql[] __asm__("d_0828367c");
extern const char oa_sqlCmplxTypeNameByPid[] __asm__("s_0828387c");
extern const char oa_sqlOICmplxSetField[] __asm__("s_08283958");

int ObjectAccessCore_OICmplx_SetField(struct ObjectAccessCore *core, int item, int type, const char *field,
                                      const char *const value) __asm__("FUN_08077aa0");

int ObjectAccessCore_OICmplx_SetField(struct ObjectAccessCore *core, int item, int type, const char *field,
                                      const char *const value)
{
    char sql[512];
    int cols;
    char *err;
    char **res;
    int rows;
    int ret = 1;
    char *table;
    char *qvalue;

    table = 0;
    err = 0;
    res = 0;
    sql[0] = oa_emptySql[0];
    memset(sql + 1, 0, sizeof(sql) - 1);
    rows = 0;
    cols = 0;
    if (core == 0)
        ret = 4;
    else if (field == 0)
        ret = 4;
    else if (value == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        StarRec_PAL_sprintf(sql, oa_sqlCmplxTypeNameByPid, type);
        if (Unidb_GetTable(core->db, sql, &res, &rows, &cols, &err) != 0) {
            ret = 8;
            ObjectAccessCore_FreeResult(&err);
        } else if (cols == 1 && rows == 1)
            table = res[1];
        else {
            ret = 8;
            Unidb_FreeTable(res);
            __asm__ ("" : : "r" (table));
        }
        if (ret == 1) {
            __asm__ ("" : : "r" (table));
            qvalue = Unidb_Quote(value);
            StarRec_PAL_sprintf(sql, oa_sqlOICmplxSetField, table, field, qvalue, item);
            if (Unidb_Exec(core->db, sql, &err) != 0) {
                ret = 8;
                ObjectAccessCore_FreeResult(&err);
            }
            Unidb_Free(qvalue);
            Unidb_FreeTable(res);
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
