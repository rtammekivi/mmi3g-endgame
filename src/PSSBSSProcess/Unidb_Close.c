/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef struct sqlite3 sqlite3;

int sqlite3_close(sqlite3 *db);
int Unidb_GetDb(int id, sqlite3 **db) __asm__("FUN_080b4570");
int Unidb_MapResult(int rc) __asm__("FUN_080b4498");
int Unidb_Unregister(int id) __asm__("FUN_080b4ae0");

int Unidb_Close(int id) __asm__("FUN_080b4ba0");

int Unidb_Close(int id)
{
    int ret = 102;
    sqlite3 *db = 0;
    int rc;

    if (Unidb_GetDb(id, &db) == 0) {
        rc = sqlite3_close(db);
        ret = rc;
        if (rc != 0) {
            if (rc == 1)
                ret = 102;
            else
                ret = Unidb_MapResult(rc);
        } else if (Unidb_Unregister(id) != 0)
            ret = 102;
    }
    return ret;
}
