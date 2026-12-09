/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int *DataBase_GetDb(void) __asm__("FUN_080a63b4");
int Unidb_ObjectExists(int id, const char *name, int type) __asm__("FUN_080b47bc");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int Unidb_Exec(int id, const char *sql, char **err) __asm__("FUN_080b46d4");
void DataBase_FreeResult(char **res) __asm__("FUN_080a6438");
int DataBase_StopPlugins(void) __asm__("FUN_080abc48");

extern int database_state __asm__("d_0839f498");

extern const char col_ID[] __asm__("d_082d1e40");
extern const char col_BKGRND_DWNLD[] __asm__("s_082d1e44");
extern const char tab_phonebooks[] __asm__("s_082d1e54");
extern const char tab_entries[] __asm__("s_082d1ea8");
extern const char col_PB_ID[] __asm__("s_082d1ec4");
extern const char col_SIM_ID[] __asm__("s_082d1f0c");
extern const char col_DEV_ID[] __asm__("s_082d1f1c");
extern const char tab_phones[] __asm__("s_082d1f24");
extern const char col_TYPE[] __asm__("s_082d1f60");
extern const char tab_phonebookType[] __asm__("s_082d1f68");
extern const char col_DEVPB_ID[] __asm__("s_082d1fe8");
extern const char col_NAME[] __asm__("s_082d1ff4");
extern const char col_NUMBER[] __asm__("s_082d1ffc");
extern const char col_NR_TYPE[] __asm__("s_082d2004");
extern const char col_CAT[] __asm__("d_082d200c");
extern const char col_CLASS[] __asm__("s_082d2010");
extern const char col_SOUND[] __asm__("s_082d2018");
extern const char s_begin[] __asm__("s_082d215c");
extern const char fmt_createPbType[] __asm__("s_082d219c");
extern const char col_PB_TYPE_ID[] __asm__("s_082d21e4");
extern const char col_PHONE_ID[] __asm__("s_082d21f0");
extern const char fmt_createPhonebooks[] __asm__("s_082d21fc");
extern const char fmt_insertPbTrigger[] __asm__("s_082d228c");
extern const char fmt_createEntries[] __asm__("s_082d2318");
extern const char fmt_createPhones[] __asm__("s_082d23d8");
extern const char fmt_insertPhoneTrigger[] __asm__("s_082d2458");
extern const char trg_phonesDelete[] __asm__("s_082d24e0");
extern const char fmt_deleteTrigger[] __asm__("s_082d2500");
extern const char trg_phonebookDelete[] __asm__("s_082d257c");
extern const char s_commit[] __asm__("s_082d25a0");
extern const char s_rollback[] __asm__("s_082d25d4");

int DataBase_Start(void) __asm__("FUN_080acafc");

static inline int sDataBase_CreateSysTables(void)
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
    if (Unidb_ObjectExists(*db, tab_phonebookType, 0) == 103)
        goto end;
    if (Unidb_Exec(*db, s_begin, &err) != 0) {
        ret = 4;
        DataBase_FreeResult(&err);
    } else
        began = 1;
    if (ret != 0)
        goto end;
    if (Unidb_ObjectExists(*db, tab_phonebookType, 0) != 103) {
        StarRec_PAL_sprintf(sql, fmt_createPbType, tab_phonebookType, col_ID, col_TYPE);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 4;
            DataBase_FreeResult(&err);
        }
    }
    if (ret != 0)
        goto end;
    if (Unidb_ObjectExists(*db, tab_phonebooks, 0) != 103) {
        StarRec_PAL_sprintf(sql, fmt_createPhonebooks, tab_phonebooks, col_ID, col_PB_TYPE_ID, col_PHONE_ID,
                            col_BKGRND_DWNLD);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 4;
            DataBase_FreeResult(&err);
        } else {
            StarRec_PAL_sprintf(sql, fmt_insertPbTrigger, tab_phonebooks, tab_phonebooks);
            if (Unidb_Exec(*db, sql, &err) != 0) {
                ret = 3;
                DataBase_FreeResult(&err);
            }
        }
    }
    if (ret == 0 && Unidb_ObjectExists(*db, tab_entries, 0) != 103) {
        StarRec_PAL_sprintf(sql, fmt_createEntries, tab_entries, col_ID, col_PB_ID, col_DEVPB_ID, col_NAME, 64,
                            col_NUMBER, 40, col_NR_TYPE, col_CAT, col_CLASS, col_SOUND, 64);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 3;
            DataBase_FreeResult(&err);
        }
    }
    if (ret != 0)
        goto end;
    if (Unidb_ObjectExists(*db, tab_phones, 0) != 103) {
        StarRec_PAL_sprintf(sql, fmt_createPhones, tab_phones, col_ID, col_SIM_ID, col_DEV_ID);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 3;
            DataBase_FreeResult(&err);
        } else {
            StarRec_PAL_sprintf(sql, fmt_insertPhoneTrigger, tab_phones, tab_phones);
            if (Unidb_Exec(*db, sql, &err) != 0) {
                ret = 3;
                DataBase_FreeResult(&err);
            }
        }
    }
    if (ret != 0)
        goto end;
    if (Unidb_ObjectExists(*db, trg_phonesDelete, 1) != 103) {
        StarRec_PAL_sprintf(sql, fmt_deleteTrigger, trg_phonesDelete, tab_phones, tab_phonebooks, col_PHONE_ID, col_ID,
                            tab_phones);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 3;
            DataBase_FreeResult(&err);
        }
    }
    if (ret != 0)
        goto end;
    if (Unidb_ObjectExists(*db, trg_phonebookDelete, 1) != 103) {
        StarRec_PAL_sprintf(sql, fmt_deleteTrigger, trg_phonebookDelete, tab_phonebooks, tab_entries, col_PB_ID, col_ID,
                            tab_phonebooks);
        if (Unidb_Exec(*db, sql, &err) != 0) {
            ret = 3;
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

int DataBase_Start(void)
{
    int ret = 0;

    if (database_state == 0) {
        ret = sDataBase_CreateSysTables();
        if (ret == 0) {
            ret = DataBase_StopPlugins();
            if (ret != 0)
                database_state = 0;
            else
                database_state = 1;
        } else
            database_state = 0;
    } else
        ret = 4;
    return ret;
}
