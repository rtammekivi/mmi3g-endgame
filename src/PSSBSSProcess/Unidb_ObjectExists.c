/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef struct sqlite3 sqlite3;

char *sqlite3_mprintf(const char *fmt, ...);
void sqlite3_free(char *p);

int Unidb_GetDb(int id, sqlite3 **db) __asm__("FUN_080b4570");
void Unidb_FreeResult(int id, char **result) __asm__("FUN_080b4648");
int Unidb_GetTable(int id, const char *sql, char ***result, int *nrow, int *ncol, char **err) __asm__("FUN_080b4738");

extern const char fmt_table[] __asm__("s_082d3074");
extern const char fmt_index[] __asm__("s_082d30f0");
extern const char fmt_trigger[] __asm__("s_082d316c");

int Unidb_ObjectExists(int id, const char *name, int type) __asm__("FUN_080b47bc");

int Unidb_ObjectExists(int id, const char *name, int type)
{
    int ret = 0;
    char *sql;
    char **result = 0;
    char *err = 0;
    sqlite3 *db = 0;
    int nrow = 0;
    int ncol = 0;

    sql = 0;
    if (Unidb_GetDb(id, &db) != 0)
        ret = 102;
    else if (name == 0)
        ret = 1;
    else if (type == 0)
        sql = sqlite3_mprintf(fmt_table, name);
    else if (type == 2)
        sql = sqlite3_mprintf(fmt_index, name);
    else if (type == 1)
        sql = sqlite3_mprintf(fmt_trigger, name);
    else
        ret = 1;
    if (ret == 0) {
        if (Unidb_GetTable(id, sql, &result, &nrow, &ncol, &err) != 0)
            ret = 1;
        else
            ret = nrow == 1 ? 103 : 104;
        sqlite3_free(sql);
        Unidb_FreeResult(id, result);
    }
    return ret;
}
