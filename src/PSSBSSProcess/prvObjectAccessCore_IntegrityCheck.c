/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OACore {
    int id;
};

void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int Unidb_GetTable(int id, const char *sql, char ***result, int *nrow, int *ncol, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **result) __asm__("FUN_080b4ef8");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

extern const char d_08286430[] __asm__("d_08286430");
extern const char sql_integrityCheck[] __asm__("s_08286940");
extern const char d_0828695a[] __asm__("d_0828695a");

int prvObjectAccessCore_IntegrityCheck(struct OACore *db) __asm__("FUN_08079c8c");

int prvObjectAccessCore_IntegrityCheck(struct OACore *db)
{
    char sql[512];
    int ncol;
    char *err;
    char **result;
    int nrow;
    char **pErr;
    int ret = 1;
    int r;

    nrow = 0;
    err = 0;
    result = 0;
    ncol = 0;
    sql[0] = d_08286430[0];
    memset(sql + 1, 0, sizeof(sql) - 1);
    if (db == 0)
        ret = 4;
    else {
        StarRec_PAL_sprintf(sql, sql_integrityCheck);
        r = Unidb_GetTable(db->id, sql, &result, &nrow, &ncol, pErr = &err);
        if (r != 0) {
            __asm__ ("" : : "m" (ncol));
            if (r == 11)
                ret = 15;
            else
                ret = 7;
            ObjectAccessCore_FreeResult(pErr);
        } else {
            if (nrow > 0 && ncol == 1) {
                if (StarRec_PAL_strcmp(result[1], d_0828695a + 2) != 0) {
                    ret = 15;
                    __asm__ ("" : : "m" (nrow));
                }
            } else
                ret = 7;
            Unidb_FreeTable(result);
        }
    }
    return ret;
}
