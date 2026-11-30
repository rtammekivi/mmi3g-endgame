/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int *DataBase_GetDb(void) __asm__("FUN_080a63b4");
int Unidb_Exec(int id, const char *sql, char **err) __asm__("FUN_080b46d4");
void DataBase_FreeResult(char **res) __asm__("FUN_080a6438");

extern const char s_vacuum[] __asm__("s_082c5bf4");

int DataBase_Vacuum(int busy) __asm__("FUN_080a63d8");

int DataBase_Vacuum(int busy)
{
    int ret = 0;
    char *err = 0;
    int *db = DataBase_GetDb();

    if (db == 0)
        ret = 2;
    else if (busy == 0) {
        if (Unidb_Exec(*db, s_vacuum, &err) != 0) {
            ret = 2;
            DataBase_FreeResult(&err);
        }
    } else
        ret = 1;
    return ret;
}
