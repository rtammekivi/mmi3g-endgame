/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int *DataBase_GetDb(void) __asm__("FUN_080a63b4");
int MtagPlugin_PhonebookCheck(int pbId) __asm__("FUN_080a6e6c");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int Unidb_Exec(int id, const char *sql, char **err) __asm__("FUN_080b46d4");
void DataBase_FreeResult(char **res) __asm__("FUN_080a6438");

extern const char s_deleteFmt[] __asm__("s_082c6130");
extern const char s_mtagPhonebooks[] __asm__("s_082c5d74");
extern const char s_id[] __asm__("s_082c5e34");
extern const char s_begin[] __asm__("s_082c6150");
extern const char s_commit[] __asm__("s_082c617c");
extern const char s_rollback[] __asm__("s_082c61a8");

int MtagPlugin_RemovePhonebook(int pbId) __asm__("FUN_080a6f74");

int MtagPlugin_RemovePhonebook(int pbId)
{
    int ret = 0;
    char sql[1024];
    char *err;
    int began;
    int *db = DataBase_GetDb();

    if (db == 0)
        ret = 3;
    else if (MtagPlugin_PhonebookCheck(pbId) != 1)
        ret = 1;
    else {
        err = 0;
        began = 0;
        StarRec_PAL_sprintf(sql, s_deleteFmt, s_mtagPhonebooks, s_id, pbId);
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
