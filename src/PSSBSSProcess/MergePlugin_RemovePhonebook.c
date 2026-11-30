/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int *DataBase_GetDb(void) __asm__("FUN_080a63b4");
int MergePlugin_PhonebookCheck(int pbId) __asm__("FUN_080a818c");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int Unidb_Exec(int id, const char *sql, char **err) __asm__("FUN_080b46d4");
void DataBase_FreeResult(char **res) __asm__("FUN_080a6438");

extern const char s_deleteFmt[] __asm__("s_082c6c94");
extern const char s_mergeTable[] __asm__("s_082c6754");
extern const char s_id[] __asm__("s_082c6818");
extern const char s_begin[] __asm__("s_082c6cb4");
extern const char s_commit[] __asm__("s_082c6ce0");
extern const char s_rollback[] __asm__("s_082c6d0c");

int MergePlugin_RemovePhonebook(int pbId) __asm__("FUN_080a8294");

int MergePlugin_RemovePhonebook(int pbId)
{
    int ret = 0;
    char sql[1024];
    char *err;
    int began;
    int *db = DataBase_GetDb();

    if (db == 0)
        ret = 3;
    else if (MergePlugin_PhonebookCheck(pbId) != 1)
        ret = 1;
    else {
        err = 0;
        began = 0;
        StarRec_PAL_sprintf(sql, s_deleteFmt, s_mergeTable, s_id, pbId);
        if (Unidb_Exec(*db, s_begin, &err) != 0) {
            ret = 3;
            DataBase_FreeResult(&err);
        } else
            began = 1;
        if (ret == 0 && Unidb_Exec(*db, sql, &err) != 0) {
            ret = 3;
            DataBase_FreeResult(&err);
        }
        if (began == 1) {
            if (ret == 0) {
                if (Unidb_Exec(*db, s_commit, &err) != 0) {
                    ret = 4;
                    DataBase_FreeResult(&err);
                }
            } else if (Unidb_Exec(*db, s_rollback, &err) != 0) {
                ret = 4;
                DataBase_FreeResult(&err);
            }
        }
    }
    return ret;
}
