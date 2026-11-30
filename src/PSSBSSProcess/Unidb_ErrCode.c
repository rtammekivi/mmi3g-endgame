/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef struct sqlite3 sqlite3;

int Unidb_GetDb(int id, sqlite3 **db) __asm__("FUN_080b4570");
int Unidb_MapResult(int rc) __asm__("FUN_080b4498");
int sqlite3_errcode(sqlite3 *db);
int Unidb_ErrCode(int id) __asm__("FUN_080b460c");

int Unidb_ErrCode(int id)
{
    sqlite3 *db = 0;

    if (Unidb_GetDb(id, &db))
        return 102;
    return Unidb_MapResult(sqlite3_errcode(db));
}
