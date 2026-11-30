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
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

extern const char oa_emptySql[] __asm__("d_0828367c");
extern const char oa_sqlCmplxTypeName[] __asm__("s_0828357c");
extern const char oa_sqlOICmplxGetIDs[] __asm__("s_082838fc");

int ObjectAccessCore_OICmplx_GetIDs(struct ObjectAccessCore *core, int object, int type, int **ids, int *count) __asm__("FUN_0807766c");

int ObjectAccessCore_OICmplx_GetIDs(struct ObjectAccessCore *core, int object, int type, int **ids, int *const count)
{
    char sql[512];
    int cols;
    char *err;
    char **res;
    int rows;
    char **fields;
    int ret = 1;
    char *table;
    int i;

    table = 0;
    res = 0;
    fields = 0;
    err = 0;
    sql[0] = oa_emptySql[0];
    memset(sql + 1, 0, sizeof(sql) - 1);
    rows = 0;
    cols = 0;
    if (core == 0)
        ret = 4;
    else if (ids == 0)
        ret = 4;
    else if (*ids != 0)
        ret = 4;
    else if (count == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        StarRec_PAL_sprintf(sql, oa_sqlCmplxTypeName, type);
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
            StarRec_PAL_sprintf(sql, oa_sqlOICmplxGetIDs, table, object);
            if (Unidb_GetTable(core->db, sql, &fields, &rows, &cols, &err) != 0) {
                ret = 8;
                ObjectAccessCore_FreeResult(&err);
            } else {
                if (cols == 1) {
                    *count = rows;
                    if (rows > 0) {
                        if ((*ids = internStarRec_PAL_calloc(rows, sizeof(int))) == 0)
                            ret = 6;
                        else
                            for (i = 0; i < rows; i++)
                                (*ids)[i] = StarRec_PAL_atoi32(fields[cols + i]);
                    }
                } else if (cols == 0)
                    *count = 0;
                else
                    ret = 7;
                Unidb_FreeTable(fields);
            }
            Unidb_FreeTable(res);
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
