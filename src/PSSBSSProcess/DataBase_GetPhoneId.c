/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int *DataBase_GetDb(void) __asm__("FUN_080a63b4");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int MtagPlugin_SelectInt(const char *table, const char *col, void *names, void *values, void *types, int *out)
    __asm__("FUN_080a6708");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int Unidb_Exec(int id, const char *sql, char **err) __asm__("FUN_080b46d4");
void DataBase_FreeResult(char **res) __asm__("FUN_080a6438");

extern const char col_ID[] __asm__("d_082d1e40");
extern const char s_simId[] __asm__("s_082d1f0c");
extern const char s_string[] __asm__("s_082d1f14");
extern const char s_devId[] __asm__("s_082d1f1c");
extern const char s_phonesTable[] __asm__("s_082d1f24");
extern const char s_insertFmt[] __asm__("s_082d1f34");

int DataBase_GetPhoneId(const char *devId, const char *simId, int *id) __asm__("FUN_080abde8");

int DataBase_GetPhoneId(const char *devId, const char *simId, int *id)
{
    int ret = 1;
    char sql[1024];
    void *names = 0;
    void *values = 0;
    void *types = 0;
    char *err = 0;
    int *db;

    if (devId == 0)
        ret = 0;
    else if (simId == 0)
        ret = 0;
    else if (id == 0)
        ret = 0;
    else if ((db = DataBase_GetDb()) == 0)
        ret = 0;
    else if (GCFStrArray_Init(&names) != 0)
        ret = 0;
    else if (GCFStrArray_Init(&values) != 0)
        ret = 0;
    else if (GCFStrArray_Init(&types) != 0)
        ret = 0;
    else if (GCFStrArray_Add(names, s_simId) != 0)
        ret = 0;
    else if (GCFStrArray_Add(values, simId) != 0)
        ret = 0;
    else if (GCFStrArray_Add(types, s_string) != 0)
        ret = 0;
    else if (GCFStrArray_Add(names, s_devId) != 0)
        ret = 0;
    else if (GCFStrArray_Add(values, devId) != 0)
        ret = 0;
    else if (GCFStrArray_Add(types, s_string) != 0)
        ret = 0;
    else if (MtagPlugin_SelectInt(s_phonesTable, col_ID, names, values, types, id) != 1) {
        StarRec_PAL_sprintf(sql, s_insertFmt, s_phonesTable, s_simId, s_devId, simId, devId);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 0;
            DataBase_FreeResult(&err);
        } else if (MtagPlugin_SelectInt(s_phonesTable, col_ID, names, values, types, id) != 1)
            ret = 0;
    }
    if (names != 0 && GCFStrArray_DeInit(&names) != 0)
        ret = 0;
    if (values != 0 && GCFStrArray_DeInit(&values) != 0)
        ret = 0;
    if (types != 0 && GCFStrArray_DeInit(&types) != 0)
        ret = 0;
    return ret;
}
