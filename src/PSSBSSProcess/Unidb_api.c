/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef struct sqlite3 sqlite3;
typedef struct sqlite3_stmt sqlite3_stmt;

long long sqlite3_last_insert_rowid(sqlite3 *db);
void *sqlite3_trace(sqlite3 *db, void (*cb)(void *, const char *), void *arg);
int sqlite3_prepare(sqlite3 *db, const char *sql, int n, sqlite3_stmt **stmt, const char **tail);
int sqlite3_bind_blob(sqlite3_stmt *stmt, int i, const void *p, int n, void (*del)(void *));
int sqlite3_bind_int(sqlite3_stmt *stmt, int i, int v);
int sqlite3_bind_text(sqlite3_stmt *stmt, int i, const char *s, int n, void (*del)(void *));
int sqlite3_step(sqlite3_stmt *stmt);
int sqlite3_finalize(sqlite3_stmt *stmt);
int sqlite3_reset(sqlite3_stmt *stmt);
int sqlite3_create_collation(sqlite3 *db, const char *name, int enc, void *arg,
                             int (*cmp)(void *, int, const void *, int, const void *));
char *sqlite3_mprintf(const char *fmt, ...);
int sqlite3_busy_timeout(sqlite3 *db, int ms);
void sqlite3_free_table(char **result);
int StarRec_PAL_sscanf(const char *s, const char *fmt, ...) __asm__("FUN_0804920c");

int Unidb_GetDb(int id, sqlite3 **db) __asm__("FUN_080b4570");
int Unidb_MapResult(int rc) __asm__("FUN_080b4498");
long long Unidb_LastInsertRowid(int id) __asm__("FUN_080b4c08");
int Unidb_Trace(int id, void (*cb)(void *, const char *), void *arg) __asm__("FUN_080b4c3c");
int Unidb_Prepare(int id, const char *sql, int n, sqlite3_stmt **stmt, const char **tail) __asm__("FUN_080b4c88");
int Unidb_BindBlob(sqlite3_stmt *stmt, int i, const void *p, int n, void (*del)(void *)) __asm__("FUN_080b4cf4");
int Unidb_BindInt(sqlite3_stmt *stmt, int i, int v) __asm__("FUN_080b4d24");
int Unidb_BindText(sqlite3_stmt *stmt, int i, const char *s, int n) __asm__("FUN_080b4d50");
int Unidb_Step(sqlite3_stmt *stmt) __asm__("FUN_080b4d80");
int Unidb_Finalize(sqlite3_stmt *stmt) __asm__("FUN_080b4dac");
int Unidb_Reset(sqlite3_stmt *stmt) __asm__("FUN_080b4dd8");
int Unidb_CreateCollation(int id, const char *name, int enc, void *arg,
                          int (*cmp)(void *, int, const void *, int, const void *)) __asm__("FUN_080b4e04");
char *Unidb_Quote(const char *s) __asm__("FUN_080b4e64");
int Unidb_SetBusyTimeout(int id, const char *opt) __asm__("FUN_080b4e8c");
void Unidb_FreeTable(char **result) __asm__("FUN_080b4ef8");

extern const char fmt_quote[] __asm__("d_082d35bc");
extern const char fmt_busyTimeout[] __asm__("s_082d35c0");

long long Unidb_LastInsertRowid(int id)
{
    sqlite3 *db = 0;

    if (Unidb_GetDb(id, &db) != 0)
        return -1;
    return sqlite3_last_insert_rowid(db);
}

int Unidb_Trace(int id, void (*cb)(void *, const char *), void *arg)
{
    int ret = 0;
    sqlite3 *db = 0;

    if (Unidb_GetDb(id, &db) != 0)
        ret = 102;
    else
        sqlite3_trace(db, cb, arg);
    return ret;
}

int Unidb_Prepare(int id, const char *sql, int n, sqlite3_stmt **stmt, const char **tail)
{
    sqlite3 *db = 0;

    if (Unidb_GetDb(id, &db) != 0)
        return 102;
    if (stmt == 0)
        return 1;
    if (tail == 0)
        return 1;
    if (sql == 0)
        return 1;
    return Unidb_MapResult(sqlite3_prepare(db, sql, n, stmt, tail));
}

int Unidb_BindBlob(sqlite3_stmt *stmt, int i, const void *p, int n, void (*del)(void *))
{
    int ret = 1;

    if (stmt != 0)
        ret = Unidb_MapResult(sqlite3_bind_blob(stmt, i, p, n, del));
    return ret;
}

int Unidb_BindInt(sqlite3_stmt *stmt, int i, int v)
{
    int ret = 1;

    if (stmt != 0)
        ret = Unidb_MapResult(sqlite3_bind_int(stmt, i, v));
    return ret;
}

int Unidb_BindText(sqlite3_stmt *stmt, int i, const char *s, int n)
{
    int ret = 1;

    if (stmt != 0)
        ret = Unidb_MapResult(sqlite3_bind_text(stmt, i, s, n, (void (*)(void *))-1));
    return ret;
}

int Unidb_Step(sqlite3_stmt *stmt)
{
    int ret = 1;

    if (stmt != 0)
        ret = Unidb_MapResult(sqlite3_step(stmt));
    return ret;
}

int Unidb_Finalize(sqlite3_stmt *stmt)
{
    int ret = 1;

    if (stmt != 0)
        ret = Unidb_MapResult(sqlite3_finalize(stmt));
    return ret;
}

int Unidb_Reset(sqlite3_stmt *stmt)
{
    int ret = 1;

    if (stmt != 0)
        ret = Unidb_MapResult(sqlite3_reset(stmt));
    return ret;
}

int Unidb_CreateCollation(int id, const char *name, int enc, void *arg,
                          int (*cmp)(void *, int, const void *, int, const void *))
{
    sqlite3 *db = 0;

    if (Unidb_GetDb(id, &db) != 0)
        return 102;
    if (name == 0)
        return 1;
    return Unidb_MapResult(sqlite3_create_collation(db, name, enc, arg, cmp));
}

char *Unidb_Quote(const char *s)
{
    char *ret = 0;

    if (s != 0)
        ret = sqlite3_mprintf(fmt_quote, s);
    return ret;
}

int Unidb_SetBusyTimeout(int id, const char *opt)
{
    int ret = 1;
    sqlite3 *db = 0;
    int ms;

    if (Unidb_GetDb(id, &db) != 0)
        ret = 102;
    else if (opt != 0) {
        ms = 0;
        if (StarRec_PAL_sscanf(opt, fmt_busyTimeout, &ms) == 1)
            if (sqlite3_busy_timeout(db, ms) == 0)
                ret = 0;
            else
                ret = 1;
    }
    return ret;
}

void Unidb_FreeTable(char **result)
{
    sqlite3_free_table(result);
}
