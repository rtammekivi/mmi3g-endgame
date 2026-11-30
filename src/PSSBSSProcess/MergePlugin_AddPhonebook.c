/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int *DataBase_GetDb(void) __asm__("FUN_080a63b4");
int MergePlugin_TypeExists(int type) __asm__("FUN_080a84a8");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int Unidb_Exec(int id, const char *sql, char **err) __asm__("FUN_080b46d4");
void DataBase_FreeResult(char **res) __asm__("FUN_080a6438");
long long Unidb_LastInsertRowid(int id) __asm__("FUN_080b4c08");

extern const char s_insertFmt[] __asm__("s_082c6d90");
extern const char s_mergeTable[] __asm__("s_082c6754");
extern const char s_pbTypeId[] __asm__("s_082c67a8");

int MergePlugin_AddPhonebook(int type, int *id) __asm__("FUN_080a8764");

int MergePlugin_AddPhonebook(int type, int *id)
{
    int ret = 1;
    char sql[1024];
    char *err = 0;
    int *db;

    if (id == 0)
        ret = 0;
    else if ((db = DataBase_GetDb()) == 0)
        ret = 0;
    else if (MergePlugin_TypeExists(type) == 0)
        ret = 0;
    else {
        StarRec_PAL_sprintf(sql, s_insertFmt, s_mergeTable, s_pbTypeId, type);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 0;
            DataBase_FreeResult(&err);
        }
        *id = Unidb_LastInsertRowid(*db);
    }
    return ret;
}
