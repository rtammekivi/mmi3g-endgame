/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int *DataBase_GetDb(void) __asm__("FUN_080a63b4");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int Unidb_Exec(int id, const char *sql, char **err) __asm__("FUN_080b46d4");
void DataBase_FreeResult(char **res) __asm__("FUN_080a6438");

extern const char col_ID[] __asm__("d_082d1e40");
extern const char col_BKGRND_DWNLD[] __asm__("s_082d1e44");
extern const char tab_phonebooks[] __asm__("s_082d1e54");
extern const char fmt_deleteEntries[] __asm__("s_082d1e68");
extern const char tab_entries[] __asm__("s_082d1ea8");
extern const char col_PB_ID[] __asm__("s_082d1ec4");
extern const char fmt_deletePhonebooks[] __asm__("s_082d1ecc");

int DataBase_StopPlugins(void) __asm__("FUN_080abc48");

int DataBase_StopPlugins(void)
{
    int ret = 0;
    char *err = 0;
    char sql[1024];
    int *db = DataBase_GetDb();

    if (db == 0)
        ret = 3;
    else {
        StarRec_PAL_sprintf(sql, fmt_deleteEntries, tab_entries, col_PB_ID, col_ID, tab_phonebooks, col_BKGRND_DWNLD);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 4;
            DataBase_FreeResult(&err);
        }
        StarRec_PAL_sprintf(sql, fmt_deletePhonebooks, tab_phonebooks, col_BKGRND_DWNLD);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 4;
            DataBase_FreeResult(&err);
        }
    }
    return ret;
}
