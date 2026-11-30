/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int *DataBase_GetDb(void) __asm__("FUN_080a63b4");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int Unidb_GetTable(int id, const char *sql, char ***result, int *nrow, int *ncol, char **err) __asm__("FUN_080b4738");
void Unidb_FreeResult(int id, char **result) __asm__("FUN_080b4648");
void DataBase_FreeResult(char **res) __asm__("FUN_080a6438");

extern const char s_bkgrndDwnld[] __asm__("s_082c5c6c");
extern const char s_basePhonebooks[] __asm__("s_082c5c58");
extern const char s_id[] __asm__("s_082c5c54");
extern const char s_pbTypeTable[] __asm__("s_082c5c7c");
extern const char s_pbTypeId[] __asm__("s_082c5c94");
extern const char s_phoneId[] __asm__("s_082c5ca0");
extern const char s_basePhones[] __asm__("s_082c5cac");
extern const char s_devId[] __asm__("s_082c5cbc");
extern const char s_selectFmt[] __asm__("s_082c5cc4");
extern const char s_simId[] __asm__("s_082c5d64");
extern const char s_type[] __asm__("s_082c5d6c");

int MtagPlugin_GetPhonebooks(void *params, void *list) __asm__("FUN_080a687c");

int MtagPlugin_GetPhonebooks(void *params, void *list)
{
    int ret = 0;
    char sql[1024];
    unsigned int num = 0;
    char *devId = 0;
    char *simId = 0;
    int ncol;
    char *err;
    char **table;
    int nrow;
    int *db;
    int i;
    int j;

    if (params == 0)
        ret = 1;
    else if (GCFStrArray_GetNumOfItems(params, &num) != 0)
        ret = 1;
    else if (num != 2)
        ret = 1;
    else if (GCFStrArray_Get(params, 0, &devId) != 0)
        ret = 1;
    else if (GCFStrArray_Get(params, 1, &simId) != 0)
        ret = 1;
    else if (list == 0)
        ret = 1;
    else if ((db = DataBase_GetDb()) == 0)
        ret = 3;
    else {
        err = 0;
        nrow = 0;
        ncol = 0;
        table = 0;
        StarRec_PAL_sprintf(sql, s_selectFmt, s_id, s_type, s_bkgrndDwnld, s_basePhonebooks, s_pbTypeTable, s_pbTypeId,
                            s_id, s_phoneId, s_id, s_basePhones, s_devId, devId, s_simId, simId);
        if (Unidb_GetTable(*db, sql, &table, &nrow, &ncol, &err) != 0) {
            ret = 3;
            DataBase_FreeResult(&err);
        } else {
            for (i = 1; i < nrow + 1; i++) {
                for (j = 0; j < ncol; j++) {
                    if (GCFStrArray_Add(list, table[i * ncol + j]) != 0)
                        ret = 4;
                }
            }
        }
        Unidb_FreeResult(*db, table);
    }
    return ret;
}
