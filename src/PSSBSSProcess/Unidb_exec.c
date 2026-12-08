/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-if-conversion */
typedef struct sqlite3 sqlite3;

int sqlite3_exec(sqlite3 *db, const char *sql, int (*cb)(void *, int, char **, char **), void *arg, char **err);
int sqlite3_get_table(sqlite3 *db, const char *sql, char ***result, int *nrow, int *ncol, char **err);
void sqlite3_free_table(char **result);
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");

int Unidb_GetDb(int id, sqlite3 **db) __asm__("FUN_080b4570");
int Unidb_MapResult(int rc) __asm__("FUN_080b4498");
void Unidb_Free(char *p) __asm__("FUN_080b455c");
void Unidb_FreeResult(int id, char **result) __asm__("FUN_080b4648");
int Unidb_Exec(int id, const char *sql, char **err) __asm__("FUN_080b46d4");
int Unidb_GetTable(int id, const char *sql, char ***result, int *nrow, int *ncol, char **err) __asm__("FUN_080b4738");

extern const char fmt_deleteResult[] __asm__("s_082d3038");
extern const char str_resultSetTable[] __asm__("s_082d3058");

void Unidb_FreeResult(int id, char **result)
{
    char sql[1024];
    sqlite3 *db = 0;
    char *err;

    if (Unidb_GetDb(id, &db) == 0) {
        StarRec_PAL_sprintf(sql, fmt_deleteResult, str_resultSetTable, result);
        if (sqlite3_exec(db, sql, 0, 0, &err) != 0 && err != 0)
            Unidb_Free(err);
    }
    sqlite3_free_table(result);
}

int Unidb_Exec(int id, const char *sql, char **err)
{
    sqlite3 *db = 0;

    if (Unidb_GetDb(id, &db) != 0)
        return 102;
    if (sql == 0 || err == 0)
        return 1;
    return Unidb_MapResult(sqlite3_exec(db, sql, 0, 0, err));
}

int Unidb_GetTable(int id, const char *sql, char ***result, int *nrow, int *ncol, char **err)
{
    sqlite3 *db = 0;

    if (Unidb_GetDb(id, &db) != 0)
        return 102;
    if (result == 0 || nrow == 0)
        return 1;
    if (ncol == 0 || err == 0)
        return 1;
    return Unidb_MapResult(sqlite3_get_table(db, sql, result, nrow, ncol, err));
}
