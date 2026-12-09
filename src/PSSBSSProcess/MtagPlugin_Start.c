/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int *DataBase_GetDb(void) __asm__("FUN_080a63b4");
int Unidb_ObjectExists(int id, const char *name, int type) __asm__("FUN_080b47bc");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int Unidb_Exec(int id, const char *sql, char **err) __asm__("FUN_080b46d4");
void DataBase_FreeResult(char **res) __asm__("FUN_080a6438");

extern int MtagPlugin_state __asm__("d_0839eecc");

extern const char s_mtagPhonebooks[] __asm__("s_082c5d74");
extern const char s_begin[] __asm__("s_082c5d88");
extern const char s_pbTypeId[] __asm__("s_082c5dc4");
extern const char s_createPhonebooks[] __asm__("s_082c5dd0");
extern const char s_id[] __asm__("s_082c5e34");
extern const char s_createInsertTrigger[] __asm__("s_082c5e38");
extern const char s_insertTrigger[] __asm__("s_082c5eb0");
extern const char s_deleteTrigger[] __asm__("s_082c5edc");
extern const char s_mtagEntries[] __asm__("s_082c5f00");
extern const char s_pbId[] __asm__("s_082c5f1c");
extern const char s_createDeleteTrigger[] __asm__("s_082c5f24");
extern const char s_mtagPbType[] __asm__("s_082c5fa0");
extern const char s_creationType[] __asm__("s_082c5fb4");
extern const char s_createPbType[] __asm__("s_082c5fc4");
extern const char s_082c600c[] __asm__("s_082c600c");
extern const char s_mtag[] __asm__("s_082c6010");
extern const char s_createEntries[] __asm__("s_082c6018");
extern const char s_pbEntryId[] __asm__("s_082c60a8");
extern const char s_devpbId[] __asm__("s_082c60b4");
extern const char s_commit[] __asm__("s_082c60c0");
extern const char s_rollback[] __asm__("s_082c60f4");

int MtagPlugin_Start(void) __asm__("FUN_080a6ac4");

static inline int sMtagPlugin_CreateSysTables(void)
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
    if (Unidb_ObjectExists(*db, s_mtagPhonebooks, 0) == 103)
        goto end;
    if (Unidb_Exec(*db, s_begin, &err) != 0) {
        ret = 4;
        DataBase_FreeResult(&err);
    } else
        began = 1;
    if (ret != 0)
        goto end;
    StarRec_PAL_sprintf(sql, s_createPhonebooks, s_mtagPhonebooks, s_id, s_pbTypeId);
    if (Unidb_Exec(*db, sql, &err) != 0) {
        ret = 4;
        DataBase_FreeResult(&err);
    } else {
        StarRec_PAL_sprintf(sql, s_createInsertTrigger, s_insertTrigger, s_mtagPhonebooks, s_mtagPhonebooks);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 3;
            DataBase_FreeResult(&err);
        }
    }
    if (ret != 0)
        goto end;
    if (Unidb_ObjectExists(*db, s_deleteTrigger, 1) != 103) {
        StarRec_PAL_sprintf(sql, s_createDeleteTrigger, s_deleteTrigger, s_mtagPhonebooks, s_mtagEntries, s_pbId,
                            s_id, s_mtagPhonebooks);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 3;
            DataBase_FreeResult(&err);
        }
    }
    if (ret != 0)
        goto end;
    if (Unidb_ObjectExists(*db, s_mtagPbType, 0) != 103) {
        StarRec_PAL_sprintf(sql, s_createPbType, s_mtagPbType, s_id, s_creationType, 15);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 4;
            DataBase_FreeResult(&err);
        }
    }
    if (ret != 0)
        goto end;
    if (Unidb_ObjectExists(*db, s_mtagEntries, 0) != 103) {
        StarRec_PAL_sprintf(sql, s_createEntries, s_mtagEntries, s_id, s_082c600c, s_mtag, s_pbEntryId, s_devpbId,
                            s_pbId);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 4;
            DataBase_FreeResult(&err);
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

int MtagPlugin_Start(void)
{
    int ret = 0;

    if (MtagPlugin_state == 0) {
        ret = sMtagPlugin_CreateSysTables();
        if (ret != 0)
            MtagPlugin_state = 0;
        else
            MtagPlugin_state = 1;
    } else
        ret = 4;
    return ret;
}
