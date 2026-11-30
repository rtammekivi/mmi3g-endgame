/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef struct sqlite3 sqlite3;

int sqlite3_open(const char *file, sqlite3 **db);
int sqlite3_close(sqlite3 *db);
int Unidb_Register(sqlite3 *db, int *id) __asm__("FUN_080b49d4");

int Unidb_Open(const char *file, int *id) __asm__("FUN_080b4a88");

int Unidb_Open(const char *file, int *id)
{
    int ret = 0;
    sqlite3 *db = 0;

    ret = 14;
    if (file != 0) {
        if (id != 0) {
            if (sqlite3_open(file, &db) == 0) {
                ret = Unidb_Register(db, id);
                if (ret != 0)
                    sqlite3_close(db);
            }
        }
    }
    return ret;
}
