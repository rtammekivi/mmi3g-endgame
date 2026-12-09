/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int *DataBase_GetDb(void) __asm__("FUN_080a63b4");
int Unidb_ObjectExists(int id, const char *name, int type) __asm__("FUN_080b47bc");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int Unidb_Exec(int id, const char *sql, char **err) __asm__("FUN_080b46d4");
void DataBase_FreeResult(char **res) __asm__("FUN_080a6438");

extern int MergePlugin_state __asm__("d_0839eed4");

extern const char s_mergePhonebooks[] __asm__("s_082c6754");
extern const char s_begin[] __asm__("s_082c676c");
extern const char s_pbTypeId[] __asm__("s_082c67a8");
extern const char s_createPhonebooks[] __asm__("s_082c67b4");
extern const char s_id[] __asm__("d_082c6818");
extern const char s_createInsertTrigger[] __asm__("s_082c681c");
extern const char s_insertTrigger[] __asm__("s_082c6894");
extern const char s_deleteTrigger[] __asm__("s_082c68c4");
extern const char s_mergeEntries[] __asm__("s_082c68f4");
extern const char s_pbId[] __asm__("s_082c6910");
extern const char s_createDeleteTrigger[] __asm__("s_082c6918");
extern const char s_mergePbType[] __asm__("s_082c6994");
extern const char s_creationType[] __asm__("s_082c69b0");
extern const char s_createPbType[] __asm__("s_082c69c0");
extern const char s_tag[] __asm__("d_082c6a08");
extern const char s_mtag[] __asm__("s_082c6a0c");
extern const char s_pbEntryId[] __asm__("s_082c6a14");
extern const char s_name[] __asm__("s_082c6a20");
extern const char s_createEntries[] __asm__("s_082c6a28");
extern const char s_createIndex[] __asm__("s_082c6abc");
extern const char s_nameIdx[] __asm__("s_082c6ad8");
extern const char s_pbIdIdx[] __asm__("s_082c6af4");
extern const char s_commit[] __asm__("s_082c6b10");
extern const char s_rollback[] __asm__("s_082c6b44");

int MergePlugin_Start(void) __asm__("FUN_080a7cb8");

static inline int sMergePlugin_CreateSysTables(void)
{
    int ret;
    char sql[1024];
    char *err;
    int began;
    int *db;

    ret = 0;
    err = 0;
    began = 0;
    db = DataBase_GetDb();
    if (db == 0) {
        ret = 3;
        goto end;
    }
    if (Unidb_ObjectExists(*db, s_mergePhonebooks, 0) == 103)
        goto end;
    if (Unidb_Exec(*db, s_begin, &err) != 0) {
        ret = 4;
        DataBase_FreeResult(&err);
    } else
        began = 1;
    if (ret != 0)
        goto end;
    if (Unidb_ObjectExists(*db, s_mergePhonebooks, 0) != 103) {
        StarRec_PAL_sprintf(sql, s_createPhonebooks, s_mergePhonebooks, s_id, s_pbTypeId);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 4;
            DataBase_FreeResult(&err);
        } else {
            StarRec_PAL_sprintf(sql, s_createInsertTrigger, s_insertTrigger, s_mergePhonebooks, s_mergePhonebooks);
            if (Unidb_Exec(*db, sql, &err) != 0) {
                ret = 3;
                DataBase_FreeResult(&err);
            }
        }
    }
    if (ret == 0 && Unidb_ObjectExists(*db, s_deleteTrigger, 1) != 103) {
        StarRec_PAL_sprintf(sql, s_createDeleteTrigger, s_deleteTrigger, s_mergePhonebooks, s_mergeEntries, s_pbId,
                            s_id, s_mergePhonebooks);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 3;
            DataBase_FreeResult(&err);
        }
    }
    if (ret != 0)
        goto end;
    if (Unidb_ObjectExists(*db, s_mergePbType, 0) != 103) {
        StarRec_PAL_sprintf(sql, s_createPbType, s_mergePbType, s_id, s_creationType, 15);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 4;
            DataBase_FreeResult(&err);
        }
    }
    if (ret != 0)
        goto end;
    if (Unidb_ObjectExists(*db, s_mergeEntries, 0) != 103) {
        StarRec_PAL_sprintf(sql, s_createEntries, s_mergeEntries, s_id, s_tag, s_mtag, s_pbEntryId, s_pbId, s_name,
                            64);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            DataBase_FreeResult(&err);
            ret = 4;
        } else {
            StarRec_PAL_sprintf(sql, s_createIndex, s_nameIdx, s_mergeEntries, s_name);
            if (Unidb_Exec(*db, sql, &err) != 0) {
                DataBase_FreeResult(&err);
                ret = 3;
            } else {
                StarRec_PAL_sprintf(sql, s_createIndex, s_pbIdIdx, s_mergeEntries, s_pbId);
                if (Unidb_Exec(*db, sql, &err) != 0) {
                    DataBase_FreeResult(&err);
                    ret = 3;
                }
            }
        }
    }
end:
    if (db != 0 && began == 1) {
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

int MergePlugin_Start(void)
{
    int ret = 0;

    if (MergePlugin_state == 0) {
        ret = sMergePlugin_CreateSysTables();
        if (ret != 0)
            MergePlugin_state = 0;
        else
            MergePlugin_state = 1;
    } else
        ret = 4;
    return ret;
}
