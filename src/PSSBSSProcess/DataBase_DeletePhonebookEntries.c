/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int *DataBase_GetDb(void) __asm__("FUN_080a63b4");
int MtagPlugin_PhonebookExists(int pbId) __asm__("FUN_080a6774");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int Unidb_Exec(int id, const char *sql, char **err) __asm__("FUN_080b46d4");
void DataBase_FreeResult(char **res) __asm__("FUN_080a6438");

extern const char s_deleteFmt[] __asm__("s_082d1eec");
extern const char s_entriesTable[] __asm__("s_082d1ea8");
extern const char s_pbId[] __asm__("s_082d1ec4");

int DataBase_DeletePhonebookEntries(int pbId) __asm__("FUN_080abd4c");

int DataBase_DeletePhonebookEntries(int pbId)
{
    int ret = 0;
    char sql[1024];
    char *err;
    int *db = DataBase_GetDb();

    if (db == 0)
        ret = 3;
    else if (MtagPlugin_PhonebookExists(pbId) == 0)
        ret = 1;
    else {
        err = 0;
        StarRec_PAL_sprintf(sql, s_deleteFmt, s_entriesTable, s_pbId, pbId);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 3;
            DataBase_FreeResult(&err);
        }
    }
    return ret;
}
