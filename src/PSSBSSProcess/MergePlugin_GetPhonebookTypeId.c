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

extern const char col_ID[] __asm__("s_082c6818");
extern const char s_type[] __asm__("s_082c69b0");
extern const char s_string[] __asm__("s_082c6d64");
extern const char s_pbTypeTable[] __asm__("s_082c6994");
extern const char s_insertFmt[] __asm__("s_082c6d6c");

int MergePlugin_GetPhonebookTypeId(const char *type, int *id) __asm__("FUN_080a85b0");

int MergePlugin_GetPhonebookTypeId(const char *type, int *id)
{
    int ret = 1;
    char sql[1024];
    void *names = 0;
    void *values = 0;
    void *types = 0;
    char *err = 0;
    int *db;

    if (id == 0)
        ret = 0;
    else if (type == 0)
        ret = 0;
    else if ((db = DataBase_GetDb()) == 0)
        ret = 0;
    else if (GCFStrArray_Init(&names) != 0)
        ret = 0;
    else if (GCFStrArray_Init(&values) != 0)
        ret = 0;
    else if (GCFStrArray_Init(&types) != 0)
        ret = 0;
    else if (GCFStrArray_Add(names, s_type) != 0)
        ret = 0;
    else if (GCFStrArray_Add(values, type) != 0)
        ret = 0;
    else if (GCFStrArray_Add(types, s_string) != 0)
        ret = 0;
    else if (MtagPlugin_SelectInt(s_pbTypeTable, col_ID, names, values, types, id) != 1) {
        StarRec_PAL_sprintf(sql, s_insertFmt, s_pbTypeTable, s_type, type);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 0;
            DataBase_FreeResult(&err);
        } else if (MtagPlugin_SelectInt(s_pbTypeTable, col_ID, names, values, types, id) != 1)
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
