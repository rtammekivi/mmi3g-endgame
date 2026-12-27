/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MergeColumn {
    char name[32];
    int merged;
    int desc;
    char collation[32];
    int (*cmp)(void *, int, const void *, int, const void *);
};

struct MergeSort {
    unsigned int id;
    char columns[20];
};

int *DataBase_GetDb(void) __asm__("FUN_080a63b4");
void DataBase_FreeResult(char **res) __asm__("FUN_080a6438");
int Unidb_ObjectExists(int id, const char *name, int type) __asm__("FUN_080b47bc");
int Unidb_Exec(int id, const char *sql, char **err) __asm__("FUN_080b46d4");
int Unidb_GetTable(int id, const char *sql, char ***result, int *nrow, int *ncol, char **err) __asm__("FUN_080b4738");
void Unidb_FreeResult(int id, char **result) __asm__("FUN_080b4648");
int Unidb_CreateCollation(int db, const char *name, int enc, void *arg,
                          int (*cmp)(void *, int, const void *, int, const void *)) __asm__("FUN_080b4e04");
int Collation_Utf8Latin(void *pArg, int nKey1, const void *pKey1, int nKey2, const void *pKey2) __asm__("FUN_080aadf0");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
int GCFStrArray_Init(void **a) __asm__("FUN_08048ea8");
int GCFStrArray_DeInit(void **a) __asm__("FUN_08047bd8");
int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");
int GCFStrArray_AddByInteger(void *a, int v) __asm__("FUN_08048a48");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_GetAsInteger(void *a, unsigned int i, int *v) __asm__("FUN_08046df4");
int BasePlugin_PhonebookCheck(int pbId) __asm__("FUN_080a6774");
int MtagPlugin_CopyStr(char *dst, unsigned int size, const char *src) __asm__("FUN_080a6a4c");
int MergePlugin_GetPhonebookIds(void *params, void *list) __asm__("FUN_080a7fc0");
int MergePlugin_PhonebookCheck(int pbId) __asm__("FUN_080a818c");
int MergePlugin_RemovePhonebook(int pbId) __asm__("FUN_080a8294");
int MergePlugin_CountEntries(int pbId, int *count) __asm__("FUN_080a8394");
int MergePlugin_TypeExists(int type) __asm__("FUN_080a84a8");
int MergePlugin_GetPhonebookTypeId(const char *type, int *id) __asm__("FUN_080a85b0");
int MergePlugin_AddPhonebook(int type, int *id) __asm__("FUN_080a8764");
int MergePlugin_SplitWords(const char *s, void *list) __asm__("FUN_080a8b48");
int MergePlugin_CreateMerged(void *ids, int type, int mode, int *pb) __asm__("FUN_080a8c98");

extern int MergePlugin_state __asm__("d_0839eed4");
extern const struct MergeColumn MergePlugin_columns[14] __asm__("d_0839eed8");
extern const struct MergeSort MergePlugin_sorts[5] __asm__("d_0839f30c");

extern const char s_mergePhonebooks[] __asm__("s_082c6754");
extern const char s_id[] __asm__("d_082c6818");
extern const char s_entries[] __asm__("s_082c68f4");
extern const char s_pbId[] __asm__("s_082c6910");
extern const char s_tag[] __asm__("d_082c6a08");
extern const char s_mtag[] __asm__("s_082c6a0c");
extern const char s_pbEntryId[] __asm__("s_082c6a14");
extern const char s_name[] __asm__("s_082c6a20");
extern const char s_baseEntries[] __asm__("s_082c6b78");
extern const char s_space[] __asm__("s_082c6dc4");
extern const char s_empty[] __asm__("s_082c6dc8");
extern const char s_appendId[] __asm__("s_082c6dcc");
extern const char s_appendOr[] __asm__("s_082c6dd4");
extern const char s_begin[] __asm__("s_082c6de4");
extern const char s_indexName[] __asm__("s_082c6e10");
extern const char s_createIndex[] __asm__("s_082c6e34");
extern const char s_number[] __asm__("s_082c6e94");
extern const char s_triggerName[] __asm__("s_082c6f9c");
extern const char s_dropTrigger[] __asm__("s_082c6ff0");
extern const char s_commit[] __asm__("s_082c7004");
extern const char s_rollback[] __asm__("s_082c7078");
extern const char s_deleteFrom[] __asm__("s_082c70a8");
extern const char s_orderBy[] __asm__("s_082c70b8");
extern const char s_mergedpb[] __asm__("s_082c70c4");
extern const char s_pb[] __asm__("d_082c70d0");
extern const char s_dot[] __asm__("d_082c70d4");
extern const char s_collate[] __asm__("s_082c70d8");
extern const char s_desc[] __asm__("s_082c70e4");
extern const char s_asc[] __asm__("d_082c70ec");
extern const char s_comma[] __asm__("d_082c70f0");
extern const char s_cat[] __asm__("d_082c70f4");
extern const char s_nrType[] __asm__("s_082c70f8");
extern const char s_class[] __asm__("s_082c7100");
extern const char s_sound[] __asm__("s_082c7108");
extern const char s_selectSorted[] __asm__("s_082c7110");
extern const char s_europeCollation[] __asm__("s_082c71d4");
extern const char s_selectCollated[] __asm__("s_082c71e8");
extern const char s_string[] __asm__("d_082c72e8");
extern const char s_selectNocase[] __asm__("s_082c72ec");
extern const char s_selectEntries[] __asm__("s_082c73f0");
extern const char s_once[] __asm__("s_082c74d0");
extern const char s_tempTable[] __asm__("s_082c74d8");
extern const char s_dropTable[] __asm__("s_082c74f0");
extern const char s_createTemp[] __asm__("s_082c7500");
extern const char s_createTrigger[] __asm__("s_082c75a0");
extern const char s_insertAll[] __asm__("s_082c76b0");
extern const char s_insertDistinct[] __asm__("s_082c7710");
extern const char s_insertEntries[] __asm__("s_082c7788");

int MergePlugin_Exec(int *handle, unsigned int cmd, void *params, void *values) __asm__("FUN_080a9a54");

static __inline__ int sMergePlugin_RemoveAll(void *const params)
{
    int ret = 0;
    unsigned int count = 0;
    void *ids = 0;
    int pbId;
    unsigned int i;

    if (GCFStrArray_Init(&ids) != 0)
        ret = 4;
    else if ((ret = MergePlugin_GetPhonebookIds(params, ids)) != 0)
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
            } else if ((ret = MergePlugin_RemovePhonebook(pbId)) != 0)
                i = count;
        }
    }
    if (ids != 0 && GCFStrArray_DeInit(&ids) != 0)
        ret = 4;
    return ret;
}

static __inline__ int sMergePlugin_Clear(void)
{
    int ret = 0;
    char sql[1024];
    char *err;
    int *db = DataBase_GetDb();

    if (db == 0)
        ret = 3;
    else {
        err = 0;
        StarRec_PAL_sprintf(sql, s_deleteFrom, s_mergePhonebooks);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 3;
            DataBase_FreeResult(&err);
        }
    }
    return ret;
}

static __inline__ const char *sMergePlugin_GetSortColumns(const unsigned int sort)
{
    const char *columns = 0;
    unsigned int i;

    if (sort <= 4) {
        for (i = 0; i <= 4; i++) {
            if (MergePlugin_sorts[i].id == sort) {
                columns = MergePlugin_sorts[i].columns;
                i = 5;
            }
        }
    }
    return columns;
}

static __inline__ int sMergePlugin_BuildOrderBy(void *const columns, char *const out)
{
    int ok = 1;
    unsigned int num = 0;
    char part[128];
    int col;
    int len;
    int pos;
    int n;
    unsigned int i;

    if (columns == 0)
        ok = 0;
    else if (out == 0)
        ok = 0;
    else if (GCFStrArray_GetNumOfItems(columns, &num) != 0)
        ok = 0;
    else {
        i = 0;
        *out = 0;
        len = MtagPlugin_CopyStr(out, 256, s_orderBy);
        if (len == -1)
            ok = 0;
        else {
            for (i = 0; i < num; i++) {
                int m = 0;

                col = 0;
                pos = 0;
                if (GCFStrArray_GetAsInteger(columns, i, &col) != 0)
                    ok = 0;
                else if ((unsigned int)col > 13)
                    ok = 0;
                else {
                    if (MergePlugin_columns[col].cmp != 0) {
                        if ((n = MtagPlugin_CopyStr(part, 128, MergePlugin_columns[col].merged == 1 ? s_mergedpb : s_pb)) == -1) {
                            ok = 0;
                            i = num;
                        } else {
                            pos += n;
                            if ((n = MtagPlugin_CopyStr(part + pos, 128 - pos, s_dot)) == -1) {
                                ok = 0;
                                i = num;
                            } else {
                                pos += n;
                                if ((n = MtagPlugin_CopyStr(part + pos, 128 - pos, MergePlugin_columns[col].name)) == -1) {
                                    ok = 0;
                                    i = num;
                                } else {
                                    pos += n;
                                    if ((n = MtagPlugin_CopyStr(part + pos, 128 - pos, s_collate)) == -1) {
                                        ok = 0;
                                        i = num;
                                    } else {
                                        pos += n;
                                        if ((n = MtagPlugin_CopyStr(part + pos, 128 - pos,
                                                                    MergePlugin_columns[col].collation)) == -1) {
                                            ok = 0;
                                            i = num;
                                        } else {
                                            pos += n;
                                            if ((n = MtagPlugin_CopyStr(part + pos, 128 - pos, s_space)) == -1) {
                                                ok = 0;
                                                i = num;
                                            } else
                                                pos += n;
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        if ((n = MtagPlugin_CopyStr(part, 128, MergePlugin_columns[col].merged == 1 ? s_mergedpb : s_pb)) == -1) {
                            ok = 0;
                            i = num;
                        } else {
                            pos += n;
                            if ((n = MtagPlugin_CopyStr(part + pos, 128 - pos, s_dot)) == -1) {
                                ok = 0;
                                i = num;
                            } else {
                                pos += n;
                                if ((n = MtagPlugin_CopyStr(part + pos, 128 - pos, MergePlugin_columns[col].name)) == -1) {
                                    ok = 0;
                                    i = num;
                                } else {
                                    pos += n;
                                    if ((n = MtagPlugin_CopyStr(part + pos, 128 - pos, s_space)) == -1) {
                                        ok = 0;
                                        i = num;
                                    } else
                                        pos += n;
                                }
                            }
                        }
                    }
                    if (ok == 1) {
                        if (MergePlugin_columns[col].desc == 1)
                            n = MtagPlugin_CopyStr(part + pos, 128 - pos, s_desc);
                        else
                            n = MtagPlugin_CopyStr(part + pos, 128 - pos, s_asc);
                        if (n == -1) {
                            ok = 0;
                            i = num;
                        } else
                            pos += n;
                    }
                    if (ok == 1 && num - 1 != i) {
                        if (MtagPlugin_CopyStr(part + pos, 128 - pos, s_comma) == -1) {
                            ok = 0;
                            i = num;
                        }
                    }
                    if (ok == 1) {
                        m = MtagPlugin_CopyStr(out + len, 256 - len, part);
                        if (m == -1) {
                            ok = 0;
                            i = num;
                        } else
                            len += m;
                    }
                }
            }
        }
    }
    return ok;
}

static __inline__ int sMergePlugin_SelectEntries(const int pbId, const unsigned int mode, void *const params,
                                                 void *const values)
{
    int ret = 0;
    char collation[256];
    char sql[1024];
    char orderBy[256];
    int total = 0;
    int from = 0;
    int to = 0;
    unsigned int num = 0;
    unsigned int sort;
    void *columns;
    unsigned int numColumns;
    int ncol;
    char *err;
    char **table;
    int nrow;
    int cnt;
    int *db;
    unsigned int k;
    int i;
    int j;

    collation[0] = 0;
    if (values == 0)
        ret = 1;
    else if (GCFStrArray_GetNumOfItems(params, &num) != 0)
        ret = 1;
    else if (mode != 6 && mode != 9 && mode != 14 && mode != 10)
        ret = 1;
    else if ((mode == 6 || mode == 9 || mode == 10) && num != 2)
        ret = 1;
    else if (mode == 14 && num != 3)
        ret = 1;
    else if (MergePlugin_PhonebookCheck(pbId) != 1)
        ret = 1;
    else if ((db = DataBase_GetDb()) == 0)
        ret = 3;
    else if (MergePlugin_CountEntries(pbId, &total) != 0)
        ret = 4;
    else if (GCFStrArray_GetAsInteger(params, 0, &from) != 0)
        ret = 4;
    else if (GCFStrArray_GetAsInteger(params, 1, &to) != 0)
        ret = 4;
    else if (from < 0 || total <= from)
        ret = 1;
    else if (to < 0 || total <= to)
        ret = 1;
    else if (from > to)
        ret = 1;
    else {
        err = 0;
        nrow = 0;
        ncol = 0;
        sort = 0;
        table = 0;
        numColumns = 0;
        columns = 0;
        cnt = to - from + 1;
        k = 0;
        sql[0] = 0;
        switch (mode) {
        case 14:
            if (GCFStrArray_GetAsInteger(params, 2, (int *)&sort) != 0)
                ret = 4;
            else if (sort > 4)
                ret = 1;
            else if (GCFStrArray_Init(&columns) != 0)
                ret = 4;
            else if (MergePlugin_SplitWords(sMergePlugin_GetSortColumns(sort), columns) == 0)
                ret = 4;
            else if (GCFStrArray_GetNumOfItems(columns, &numColumns) != 0)
                ret = 4;
            else if (numColumns == 0)
                ret = 4;
            else if (sMergePlugin_BuildOrderBy(columns, orderBy) == 0)
                ret = 4;
            else {
                StarRec_PAL_sprintf(sql, s_selectSorted, s_mergedpb, s_id, s_mergedpb, s_id, s_pb, s_name, s_pb,
                                    s_number, s_pb, s_cat, s_pb, s_nrType, s_pb, s_class, s_pb, s_sound, s_mergedpb,
                                    s_tag, s_mergedpb, s_mtag, s_id, s_name, s_tag, s_mtag, s_pbEntryId, s_entries,
                                    s_pbId, pbId, s_mergedpb, s_baseEntries, s_pb, s_mergedpb, s_pbEntryId, s_pb, s_id,
                                    orderBy, cnt, from);
                for (k = 0; k < numColumns; k++) {
                    int col = 0;

                    if (GCFStrArray_GetAsInteger(columns, k, &col) != 0)
                        ret = 4;
                    else if (MergePlugin_columns[col].cmp != 0) {
                        if (Unidb_CreateCollation(*db, MergePlugin_columns[col].collation, 1, 0,
                                                  MergePlugin_columns[col].cmp) != 0)
                            ret = 3;
                    }
                }
            }
            break;
        case 10:
            StarRec_PAL_sprintf(sql, s_selectCollated, s_id, s_id, s_name, s_number, s_cat, s_nrType, s_class, s_sound,
                                s_tag, s_mtag, s_id, s_name, s_tag, s_mtag, s_pbEntryId, s_entries, s_pbId, pbId, s_name,
                                s_europeCollation, cnt, from, s_baseEntries, s_pbEntryId, s_id);
            StarRec_PAL_sprintf(collation, s_string, s_europeCollation);
            if (Unidb_CreateCollation(*db, collation, 1, 0, Collation_Utf8Latin) != 0)
                ret = 3;
            break;
        case 9:
            StarRec_PAL_sprintf(sql, s_selectNocase, s_id, s_id, s_name, s_number, s_cat, s_nrType, s_class, s_sound,
                                s_tag, s_mtag, s_id, s_name, s_tag, s_mtag, s_pbEntryId, s_entries, s_pbId, pbId, s_name,
                                cnt, from, s_baseEntries, s_pbEntryId, s_id);
            break;
        case 6:
        default:
            StarRec_PAL_sprintf(sql, s_selectEntries, s_id, s_id, s_name, s_number, s_cat, s_nrType, s_class, s_sound,
                                s_tag, s_mtag, s_entries, s_baseEntries, s_pbEntryId, s_id, s_pbId, pbId, s_id, cnt,
                                from);
            break;
        }
        if (ret == 0) {
            if (Unidb_GetTable(*db, sql, &table, &nrow, &ncol, &err) == 0) {
                if (cnt != nrow)
                    ret = 3;
                else {
                    for (i = 1; i < nrow + 1; i++) {
                        for (j = 0; j < ncol; j++) {
                            if (table[i * ncol + j] == 0) {
                                if (GCFStrArray_Add(values, s_empty) != 0)
                                    ret = 4;
                            } else if (GCFStrArray_Add(values, table[i * ncol + j]) != 0)
                                ret = 4;
                        }
                    }
                }
            } else {
                ret = 3;
                DataBase_FreeResult(&err);
            }
        }
        if (StarRec_PAL_strlen(collation) != 0) {
            if (Unidb_CreateCollation(*db, collation, 1, 0, 0) != 0)
                ret = 3;
        }
        for (k = 0; k < numColumns; k++) {
            int col = 0;

            if (GCFStrArray_GetAsInteger(columns, k, &col) != 0)
                ret = 4;
            else if (MergePlugin_columns[col].cmp != 0) {
                if (Unidb_CreateCollation(*db, MergePlugin_columns[col].collation, 1, 0, 0) != 0)
                    ret = 3;
            }
        }
        if (columns != 0 && GCFStrArray_DeInit(&columns) != 0)
            ret = 4;
        Unidb_FreeResult(*db, table);
    }
    return ret;
}

static __inline__ int sMergePlugin_CreateSimple(void *const params, const int pbType, const unsigned int mode,
                                                int *const pbId)
{
    int ret = 0;
    char idList[1024];
    char sql[1024];
    unsigned int num = 0;
    char *err = 0;
    int *db = 0;
    unsigned int i;

    if (MergePlugin_TypeExists(pbType) == 0)
        ret = 1;
    else if (GCFStrArray_GetNumOfItems(params, &num) != 0)
        ret = 1;
    else if (num == 0)
        ret = 1;
    else if ((db = DataBase_GetDb()) == 0)
        ret = 3;
    else {
        StarRec_PAL_sprintf(idList, s_empty);
        for (i = 0; i < num; i++) {
            char *s = 0;

            if (GCFStrArray_Get(params, i, &s) != 0) {
                ret = 1;
                i = num;
            } else {
                int id = StarRec_PAL_atoi32(s);

                if (BasePlugin_PhonebookCheck(id) == 0) {
                    ret = 1;
                    i = num;
                }
                StarRec_PAL_sprintf(idList, s_appendId, idList, id);
                if (i < num - 1)
                    StarRec_PAL_sprintf(idList, s_appendOr, idList, s_pbId);
            }
        }
    }
    if (ret == 0 && db != 0 && pbId != 0) {
        if (Unidb_Exec(*db, s_begin, &err) != 0) {
            DataBase_FreeResult(&err);
            ret = 3;
        } else if (MergePlugin_AddPhonebook(pbType, pbId) != 1)
            ret = 4;
        else {
            if (ret == 0 && Unidb_ObjectExists(*db, s_tempTable, 0) == 103) {
                StarRec_PAL_sprintf(sql, s_dropTable, s_tempTable);
                if (Unidb_Exec(*db, sql, &err) != 0) {
                    DataBase_FreeResult(&err);
                    ret = 3;
                }
            }
            if (ret == 0) {
                StarRec_PAL_sprintf(sql, s_createTemp, s_tempTable, s_id, s_tag, s_mtag, s_pbId, s_pbEntryId, s_name, 64);
                if (Unidb_Exec(*db, sql, &err) != 0) {
                    DataBase_FreeResult(&err);
                    ret = 3;
                } else {
                    if (mode == 1 && Unidb_ObjectExists(*db, s_indexName, 2) != 103) {
                        StarRec_PAL_sprintf(sql, s_createIndex, s_indexName, s_baseEntries, s_name, s_pbId);
                        if (Unidb_Exec(*db, sql, &err) != 0) {
                            DataBase_FreeResult(&err);
                            ret = 3;
                        }
                    }
                    StarRec_PAL_sprintf(sql, s_createTrigger, s_triggerName, s_tempTable, s_tempTable, s_tag, s_mtag,
                                        s_id, s_tempTable, s_name, s_name, s_tempTable, s_pbId, s_pbId, s_tempTable,
                                        s_id);
                    if (ret == 0 && Unidb_Exec(*db, sql, &err) != 0) {
                        DataBase_FreeResult(&err);
                        ret = 3;
                    }
                }
            }
            if (ret == 0) {
                if (mode == 0)
                    StarRec_PAL_sprintf(sql, s_insertAll, s_tempTable, s_pbEntryId, s_name, s_pbId, s_id, s_name, *pbId,
                                        s_baseEntries, s_pbId, idList, s_id);
                else
                    StarRec_PAL_sprintf(sql, s_insertDistinct, s_tempTable, s_pbEntryId, s_name, s_pbId, s_id, s_name,
                                        *pbId, s_baseEntries, s_pbId, idList, s_number, s_id);
                if (Unidb_Exec(*db, sql, &err) != 0) {
                    DataBase_FreeResult(&err);
                    ret = 3;
                } else {
                    StarRec_PAL_sprintf(sql, s_dropTrigger, s_triggerName);
                    if (Unidb_Exec(*db, sql, &err) != 0) {
                        DataBase_FreeResult(&err);
                        ret = 3;
                    }
                }
            }
            if (ret == 0) {
                StarRec_PAL_sprintf(sql, s_insertEntries, s_entries, s_pbEntryId, s_name, s_pbId, s_tag, s_mtag,
                                    s_pbEntryId, s_name, s_pbId, s_tag, s_mtag, s_tempTable);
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
    }
    return ret;
}

int MergePlugin_Exec(int *const handle, unsigned int cmd, void *const params, void *const values)
{
    int ret = 0;
    int pbType = 0;
    int pbId = 0;
    int count = 0;

    if (MergePlugin_state == 0)
        ret = 4;
    else {
        switch (cmd) {
        case 12:
            if (handle != 0)
                ret = 1;
            else if (params == 0)
                ret = 1;
            else
                ret = sMergePlugin_RemoveAll(params);
            break;
        case 13:
            ret = sMergePlugin_Clear();
            break;
        case 11:
            if (handle != 0)
                ret = 1;
            else if (values == 0)
                ret = 1;
            else if (params == 0)
                ret = 1;
            else
                ret = MergePlugin_GetPhonebookIds(params, values);
            break;
        case 8:
            if (handle == 0)
                ret = 1;
            else
                ret = MergePlugin_RemovePhonebook(*handle);
            break;
        case 6:
        case 9:
        case 10:
        case 14:
            if (handle == 0)
                ret = 1;
            else if (params == 0)
                ret = 1;
            else
                ret = sMergePlugin_SelectEntries(*handle, cmd, params, values);
            break;
        case 7:
            if (handle == 0)
                ret = 1;
            else if (values == 0)
                ret = 1;
            else if ((ret = MergePlugin_CountEntries(*handle, &count)) != 0)
                ;
            else if (GCFStrArray_AddByInteger(values, count) != 0)
                ret = 4;
            break;
        case 0:
        case 1:
            if (handle != 0)
                ret = 1;
            else if (values == 0)
                ret = 1;
            else if (params == 0)
                ret = 1;
            else if (MergePlugin_GetPhonebookTypeId(s_once, &pbType) != 1)
                ret = 4;
            else if ((ret = sMergePlugin_CreateSimple(params, pbType, cmd, &pbId)) != 0)
                ;
            else if (GCFStrArray_AddByInteger(values, pbId) != 0)
                ret = 4;
            break;
        case 4:
        case 5:
        case 15:
            if (handle != 0)
                ret = 1;
            else if (values == 0)
                ret = 1;
            else if (params == 0)
                ret = 1;
            else if (MergePlugin_GetPhonebookTypeId(s_once, &pbType) != 1)
                ret = 4;
            else if ((ret = MergePlugin_CreateMerged(params, pbType, cmd, &pbId)) != 0)
                ;
            else if (GCFStrArray_AddByInteger(values, pbId) != 0)
                ret = 4;
            break;
        case 2:
        case 3:
            ret = 4;
            break;
        default:
            ret = 1;
            break;
        }
    }
    return ret;
}
