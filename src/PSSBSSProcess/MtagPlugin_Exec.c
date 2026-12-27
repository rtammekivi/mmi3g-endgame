/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int *DataBase_GetDb(void) __asm__("FUN_080a63b4");
void DataBase_FreeResult(char **res) __asm__("FUN_080a6438");
int Unidb_ObjectExists(int id, const char *name, int type) __asm__("FUN_080b47bc");
int Unidb_Exec(int id, const char *sql, char **err) __asm__("FUN_080b46d4");
int Unidb_GetTable(int id, const char *sql, char ***result, int *nrow, int *ncol, char **err) __asm__("FUN_080b4738");
void Unidb_FreeResult(int id, char **result) __asm__("FUN_080b4648");
int Unidb_LastInsertRowid(int id) __asm__("FUN_080b4c08");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_AddByInteger(void *a, int v) __asm__("FUN_08048a48");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_GetAsInteger(void *a, unsigned int i, int *v) __asm__("FUN_08046df4");
int BasePlugin_PhonebookCheck(int pbId) __asm__("FUN_080a6774");
int MtagPlugin_SelectInt(const char *table, const char *column, void *names, void *values, void *types,
                         int *out) __asm__("FUN_080a6708");
int MtagPlugin_PbTypeCheck(int pbType) __asm__("FUN_080a6d64");
int MtagPlugin_PhonebookCheck(int pbId) __asm__("FUN_080a6e6c");
int MtagPlugin_RemovePhonebook(int pbId) __asm__("FUN_080a6f74");
int MtagPlugin_CountEntries(int pbId, int *count) __asm__("FUN_080a7074");
int MtagPlugin_GetPhonebookIds(void *params, void *list) __asm__("FUN_080a7188");

extern int MtagPlugin_state __asm__("d_0839eecc");

extern const char s_mtagPhonebooks[] __asm__("s_082c5d74");
extern const char s_pbTypeId[] __asm__("s_082c5dc4");
extern const char s_id[] __asm__("s_082c5e34");
extern const char s_mtagEntries[] __asm__("s_082c5f00");
extern const char s_pbId[] __asm__("s_082c5f1c");
extern const char s_mtagPbType[] __asm__("s_082c5fa0");
extern const char s_creationType[] __asm__("s_082c5fb4");
extern const char s_tag[] __asm__("s_082c600c");
extern const char s_mtag[] __asm__("s_082c6010");
extern const char s_pbEntryId[] __asm__("s_082c60a8");
extern const char s_devpbId[] __asm__("s_082c60b4");
extern const char s_baseEntries[] __asm__("s_082c61fc");
extern const char s_once[] __asm__("s_082c6310");
extern const char s_string[] __asm__("s_082c6318");
extern const char s_insertString[] __asm__("s_082c6320");
extern const char s_begin[] __asm__("s_082c6344");
extern const char s_insertInt[] __asm__("s_082c6370");
extern const char s_tempTable[] __asm__("s_082c6390");
extern const char s_dropTable[] __asm__("s_082c63a8");
extern const char s_createTemp[] __asm__("s_082c63b8");
extern const char s_createIndex[] __asm__("s_082c6454");
extern const char s_indexName[] __asm__("s_082c6470");
extern const char s_createTrigger[] __asm__("s_082c648c");
extern const char s_triggerName[] __asm__("s_082c6568");
extern const char s_insertBase[] __asm__("s_082c6580");
extern const char s_insertEntries[] __asm__("s_082c65e0");
extern const char s_commit[] __asm__("s_082c6628");
extern const char s_rollback[] __asm__("s_082c6654");
extern const char s_name[] __asm__("s_082c6680");
extern const char s_number[] __asm__("s_082c6688");
extern const char s_cat[] __asm__("s_082c6690");
extern const char s_nrType[] __asm__("s_082c6694");
extern const char s_selectEntries[] __asm__("s_082c669c");

int MtagPlugin_Exec(int *handle, unsigned int cmd, void *params, void *values) __asm__("FUN_080a7354");

static __inline__ int sMtagPlugin_RemoveAll(void *const params)
{
    int ret = 0;
    unsigned int count = 0;
    void *ids = 0;
    int pbId;
    unsigned int i;

    if (GCFStrArray_Init(&ids) != 0)
        ret = 4;
    else if ((ret = MtagPlugin_GetPhonebookIds(params, ids)) != 0)
        ;
    else if (GCFStrArray_GetNumOfItems(ids, &count) != 0)
        ret = 4;
    else {
        pbId = 0;
        i = pbId;
        __asm__ ("" : "+r" (i));
        for (; i < count; i++) {
            if (GCFStrArray_GetAsInteger(ids, i, &pbId) != 0) {
                ret = 4;
                i = count;
            } else if ((ret = MtagPlugin_RemovePhonebook(pbId)) != 0)
                i = count;
        }
    }
    if (ids != 0 && GCFStrArray_DeInit(&ids) != 0)
        ret = 4;
    return ret;
}

static __inline__ int sMtagPlugin_GetCreationType(int *const pbType)
{
    int ret = 1;
    char sql[1024];
    void *names = 0;
    void *values = 0;
    void *types = 0;
    char *err = 0;
    int *db = DataBase_GetDb();

    if (db == 0)
        ret = 0;
    else if (GCFStrArray_Init(&names) != 0)
        ret = 0;
    else if (GCFStrArray_Init(&values) != 0)
        ret = 0;
    else if (GCFStrArray_Init(&types) != 0)
        ret = 0;
    else if (GCFStrArray_Add(names, s_creationType) != 0)
        ret = 0;
    else if (GCFStrArray_Add(values, s_once) != 0)
        ret = 0;
    else if (GCFStrArray_Add(types, s_string) != 0)
        ret = 0;
    else if (MtagPlugin_SelectInt(s_mtagPbType, s_id, names, values, types, pbType) != 1) {
        StarRec_PAL_sprintf(sql, s_insertString, s_mtagPbType, s_creationType, s_once);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 0;
            DataBase_FreeResult(&err);
        } else if (MtagPlugin_SelectInt(s_mtagPbType, s_id, names, values, types, pbType) != 1)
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

static __inline__ int sMtagPlugin_InsertPhonebook(const int pbType, int *const pbId)
{
    int ret = 1;
    char sql[1024];
    char *err = 0;
    int *db = DataBase_GetDb();

    if (db == 0)
        ret = 0;
    else if (MtagPlugin_PbTypeCheck(pbType) == 0)
        ret = 0;
    else {
        StarRec_PAL_sprintf(sql, s_insertInt, s_mtagPhonebooks, s_pbTypeId, pbType);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 0;
            DataBase_FreeResult(&err);
        }
        *pbId = Unidb_LastInsertRowid(*db);
    }
    return ret;
}

static __inline__ int sMtagPlugin_CreatePhonebook(void *const params, const int pbType, int *const pbId)
{
    int ret = 0;
    char sql[1024];
    unsigned int num = 0;
    int basePbId = 0;
    char *err;
    int *db;

    if (params == 0)
        ret = 1;
    else if (GCFStrArray_GetNumOfItems(params, &num) != 0)
        ret = 1;
    else if (num != 1)
        ret = 1;
    else if ((db = DataBase_GetDb()) == 0)
        ret = 3;
    else if (GCFStrArray_GetAsInteger(params, 0, &basePbId) != 0)
        ret = 1;
    else if (BasePlugin_PhonebookCheck(basePbId) == 0)
        ret = 1;
    else if (MtagPlugin_PbTypeCheck(pbType) == 0)
        ret = 1;
    else {
        err = 0;
        if (Unidb_Exec(*db, s_begin, &err) == 0) {
            if (sMtagPlugin_InsertPhonebook(pbType, pbId) != 1)
                ret = 4;
            else if (Unidb_ObjectExists(*db, s_tempTable, 0) == 103) {
                StarRec_PAL_sprintf(sql, s_dropTable, s_tempTable);
                if (Unidb_Exec(*db, sql, &err) != 0) {
                    DataBase_FreeResult(&err);
                    ret = 3;
                }
            }
            if (ret == 0) {
                StarRec_PAL_sprintf(sql, s_createTemp, s_tempTable, s_id, s_tag, s_mtag, s_pbId, s_pbEntryId, s_devpbId);
                if (Unidb_Exec(*db, sql, &err) != 0) {
                    DataBase_FreeResult(&err);
                    ret = 3;
                }
            }
            if (ret == 0) {
                StarRec_PAL_sprintf(sql, s_createIndex, s_indexName, s_tempTable, s_devpbId);
                if (Unidb_Exec(*db, sql, &err) != 0) {
                    DataBase_FreeResult(&err);
                    ret = 3;
                }
            }
            if (ret == 0) {
                StarRec_PAL_sprintf(sql, s_createTrigger, s_triggerName, s_tempTable, s_tempTable, s_tag, s_mtag, s_id,
                                    s_tempTable, s_devpbId, s_devpbId, s_tempTable, s_id);
                if (Unidb_Exec(*db, sql, &err) != 0) {
                    DataBase_FreeResult(&err);
                    ret = 3;
                }
            }
            if (ret == 0) {
                StarRec_PAL_sprintf(sql, s_insertBase, s_tempTable, s_pbEntryId, s_devpbId, s_pbId, s_id, s_devpbId,
                                    *pbId, s_baseEntries, s_pbId, basePbId, s_id);
                if (Unidb_Exec(*db, sql, &err) != 0) {
                    DataBase_FreeResult(&err);
                    ret = 3;
                }
            }
            if (ret == 0) {
                StarRec_PAL_sprintf(sql, s_insertEntries, s_mtagEntries, s_pbId, s_pbEntryId, s_devpbId, s_tag, s_mtag,
                                    s_pbId, s_pbEntryId, s_devpbId, s_tag, s_mtag, s_tempTable);
                if (Unidb_Exec(*db, sql, &err) != 0) {
                    DataBase_FreeResult(&err);
                    ret = 3;
                } else {
                    StarRec_PAL_sprintf(sql, s_dropTable, s_tempTable);
                    if (Unidb_Exec(*db, sql, &err) != 0) {
                        DataBase_FreeResult(&err);
                        ret = 3;
                    }
                }
            }
            if (ret == 0) {
                if (Unidb_Exec(*db, s_commit, &err) != 0) {
                    ret = 4;
                    DataBase_FreeResult(&err);
                }
            } else if (Unidb_Exec(*db, s_rollback, &err) != 0) {
                ret = 4;
                DataBase_FreeResult(&err);
            }
        } else {
            DataBase_FreeResult(&err);
            ret = 3;
        }
    }
    return ret;
}

static __inline__ int sMtagPlugin_SelectEntries(const int pbId, void *const params, void *const values)
{
    int ret = 0;
    char sql[1024];
    unsigned int num;
    int total = 0;
    int from = 0;
    int to = 0;
    int ncol;
    char *err;
    char **table;
    int nrow;
    int cnt;
    int *db;
    int i;
    int j;

    num = 0;
    if (values == 0)
        ret = 1;
    else if (GCFStrArray_GetNumOfItems(params, &num) != 0)
        ret = 1;
    else if (num != 2)
        ret = 1;
    else if (MtagPlugin_PhonebookCheck(pbId) != 1)
        ret = 1;
    else if ((db = DataBase_GetDb()) == 0)
        ret = 3;
    else if (MtagPlugin_CountEntries(pbId, &total) != 0)
        ret = 4;
    else if (GCFStrArray_GetAsInteger(params, 0, &from) != 0)
        ret = 4;
    else if (GCFStrArray_GetAsInteger(params, 1, &to) != 0)
        ret = 4;
    else if (from < 0)
        ret = 1;
    else if (total <= from)
        ret = 1;
    else if (to < 0)
        ret = 1;
    else if (total <= to)
        ret = 1;
    else if (from > to)
        ret = 1;
    else {
        err = 0;
        nrow = 0;
        ncol = 0;
        table = 0;
        cnt = to - from + 1;
        StarRec_PAL_sprintf(sql, s_selectEntries, s_id, s_devpbId, s_name, s_number, s_cat, s_nrType, s_tag, s_mtag,
                            s_mtagEntries, s_baseEntries, s_pbId, pbId, s_pbEntryId, s_id, s_id, cnt, from);
        if (Unidb_GetTable(*db, sql, &table, &nrow, &ncol, &err) == 0) {
            if (cnt != nrow)
                ret = 3;
            else {
                for (i = 1; i < nrow + 1; i++) {
                    for (j = 0; j < ncol; j++) {
                        if (GCFStrArray_Add(values, table[i * ncol + j]) != 0)
                            ret = 4;
                    }
                }
            }
        } else {
            ret = 3;
            DataBase_FreeResult(&err);
        }
        Unidb_FreeResult(*db, table);
    }
    return ret;
}

int MtagPlugin_Exec(int *const handle, const unsigned int cmd, void *const params, void *const values)
{
    int ret = 0;
    int pbType = 0;
    int pbId = 0;
    int count = 0;

    if (MtagPlugin_state == 0)
        ret = 4;
    else {
        switch (cmd) {
        case 8:
            if (handle != 0)
                ret = 1;
            else if (values != 0)
                ret = 1;
            else if (params == 0)
                ret = 1;
            else
                ret = sMtagPlugin_RemoveAll(params);
            break;
        case 7:
            if (handle != 0)
                ret = 1;
            else if (values == 0)
                ret = 1;
            else if (params == 0)
                ret = 1;
            else
                ret = MtagPlugin_GetPhonebookIds(params, values);
            break;
        case 0:
            if (handle != 0)
                ret = 1;
            else if (values == 0)
                ret = 1;
            else if (params == 0)
                ret = 1;
            else if (sMtagPlugin_GetCreationType(&pbType) != 1)
                ret = 4;
            else if ((ret = sMtagPlugin_CreatePhonebook(params, pbType, &pbId)) != 0)
                ;
            else if (GCFStrArray_AddByInteger(values, pbId) != 0)
                ret = 4;
            break;
        case 5:
            if (handle == 0)
                ret = 1;
            else
                ret = MtagPlugin_RemovePhonebook(*handle);
            break;
        case 3:
            if (handle == 0)
                ret = 1;
            else if (params == 0)
                ret = 1;
            else
                ret = sMtagPlugin_SelectEntries(*handle, params, values);
            break;
        case 4:
            if (handle == 0)
                ret = 1;
            else if (values == 0)
                ret = 1;
            else if ((ret = MtagPlugin_CountEntries(*handle, &count)) != 0)
                ;
            else if (GCFStrArray_AddByInteger(values, count) != 0)
                ret = 4;
            break;
        case 1:
        case 2:
            ret = 4;
            break;
        case 6:
        default:
            ret = 1;
            break;
        }
    }
    return ret;
}
