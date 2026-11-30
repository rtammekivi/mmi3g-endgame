/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef struct sqlite3 sqlite3;

char *sqlite3_mprintf(const char *fmt, ...);
void sqlite3_free(char *p);

int Unidb_GetDb(int id, sqlite3 **db) __asm__("FUN_080b4570");
void Unidb_Free(char *p) __asm__("FUN_080b455c");
int Unidb_Exec(int id, const char *sql, char **err) __asm__("FUN_080b46d4");
int Unidb_ObjectExists(int id, const char *name, int type) __asm__("FUN_080b47bc");

extern const char str_sysTable[] __asm__("s_082d31ec");
extern const char fmt_createSysTable[] __asm__("s_082d31fc");
extern const char fmt_createTrigger[] __asm__("s_082d3284");
extern const char fmt_delete[] __asm__("s_082d331c");
extern const char str_resultSetTable[] __asm__("s_082d3058");
extern const char fmt_createResultSet[] __asm__("s_082d3340");

int Unidb_CreateSysTables(int id) __asm__("FUN_080b488c");

int Unidb_CreateSysTables(int id)
{
    int ret = 0;
    sqlite3 *db = 0;
    char *err;
    char *sql;
    char *trigger;

    if (Unidb_GetDb(id, &db) != 0)
        ret = 102;
    else {
        if (Unidb_ObjectExists(id, str_sysTable, 0) == 104) {
            sql = sqlite3_mprintf(fmt_createSysTable, str_sysTable, 1024);
            trigger = sqlite3_mprintf(fmt_createTrigger, str_sysTable, str_sysTable);
            ret = Unidb_Exec(id, sql, &err);
            if (ret == 0)
                ret = Unidb_Exec(id, trigger, &err);
            if (ret != 0 && err != 0)
                Unidb_Free(err);
            sqlite3_free(sql);
            sqlite3_free(trigger);
        } else {
            sql = sqlite3_mprintf(fmt_delete, str_sysTable, id);
            if (Unidb_Exec(id, sql, &err) != 0 && err != 0)
                Unidb_Free(err);
            sqlite3_free(sql);
        }
        if (Unidb_ObjectExists(id, str_resultSetTable, 0) == 104)
            sql = sqlite3_mprintf(fmt_createResultSet, str_resultSetTable);
        else
            sql = sqlite3_mprintf(fmt_delete, str_resultSetTable, id);
        ret = Unidb_Exec(id, sql, &err);
        if (ret != 0 && err != 0)
            Unidb_Free(err);
        sqlite3_free(sql);
    }
    return ret;
}
