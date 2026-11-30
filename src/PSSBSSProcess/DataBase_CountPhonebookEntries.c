/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int *DataBase_GetDb(void) __asm__("FUN_080a63b4");
int MtagPlugin_PhonebookExists(int pbId) __asm__("FUN_080a6774");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
int Unidb_GetTable(int id, const char *sql, char ***result, int *nrow, int *ncol, char **err) __asm__("FUN_080b4738");
void Unidb_FreeResult(int id, char **result) __asm__("FUN_080b4648");
void DataBase_FreeResult(char **res) __asm__("FUN_080a6438");

extern const char s_countFmt[] __asm__("s_082d1fa4");
extern const char s_entriesTable[] __asm__("s_082d1ea8");
extern const char s_pbId[] __asm__("s_082d1ec4");

int DataBase_CountPhonebookEntries(int pbId, int *count) __asm__("FUN_080ac1b4");

int DataBase_CountPhonebookEntries(const int pbId, int *const count)
{
    int ret = 0;
    char sql[1024];
    int ncol;
    char *err;
    char **table;
    int nrow;
    int *db;

    if (count == 0)
        ret = 1;
    else if ((db = DataBase_GetDb()) == 0)
        ret = 3;
    else if (MtagPlugin_PhonebookExists(pbId) == 0)
        ret = 1;
    else {
        err = 0;
        nrow = 0;
        ncol = 0;
        table = 0;
        StarRec_PAL_sprintf(sql, s_countFmt, s_entriesTable, s_pbId, pbId);
        if (Unidb_GetTable(*db, sql, &table, &nrow, &ncol, &err) == 0) {
            if (nrow == 1)
                *count = StarRec_PAL_atoi32(table[ncol]);
        } else {
            ret = 3;
            DataBase_FreeResult(&err);
        }
        Unidb_FreeResult(*db, table);
    }
    return ret;
}
