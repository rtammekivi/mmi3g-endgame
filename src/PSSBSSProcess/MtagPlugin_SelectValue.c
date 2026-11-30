/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int *DataBase_GetDb(void) __asm__("FUN_080a63b4");
int GCFStrArray_GetNumOfItems(void *a, unsigned int *n) __asm__("FUN_08047580");
int GCFStrArray_Get(void *a, unsigned int i, char **s) __asm__("FUN_08047334");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int Unidb_GetTable(int id, const char *sql, char ***result, int *nrow, int *ncol, char **err) __asm__("FUN_080b4738");
void Unidb_FreeResult(int id, char **result) __asm__("FUN_080b4648");
void DataBase_FreeResult(char **res) __asm__("FUN_080a6438");

extern const char s_selectDistinct[] __asm__("s_082c5bfc");
extern const char s_where[] __asm__("s_082c5c18");
extern const char s_and[] __asm__("s_082c5c24");
extern const char s_numeric[] __asm__("s_082c5c2c");
extern const char s_eqNum[] __asm__("s_082c5c34");
extern const char s_eqStr[] __asm__("s_082c5c40");
extern const char s_end[] __asm__("d_082c5c4d+3");

int MtagPlugin_SelectValue(const char *table, const char *column, void *names, void *values, void *types,
                           char *buf, unsigned int size) __asm__("FUN_080a6464");

int MtagPlugin_SelectValue(const char *const table, const char *const column, void *const names, void *const values,
                           void *const types, char *const buf, const unsigned int size)
{
    int ret = 1;
    char sql[1024];
    unsigned int nnames = 0;
    unsigned int nvalues = 0;
    unsigned int ntypes = 0;
    char *name;
    char *value;
    char *type;
    int ncol;
    char *err;
    char **res;
    int nrow;
    int *db;
    unsigned int i;

    err = 0;
    nrow = 0;
    ncol = 0;
    res = 0;
    if (table == 0)
        ret = 0;
    else if (column == 0)
        ret = 0;
    else if (buf == 0)
        ret = 0;
    else if (size == 0)
        ret = 0;
    else if ((db = DataBase_GetDb()) == 0)
        ret = 0;
    else if (names == 0)
        ret = 0;
    else if (values == 0)
        ret = 0;
    else if (GCFStrArray_GetNumOfItems(names, &nnames) != 0)
        ret = 0;
    else if (GCFStrArray_GetNumOfItems(values, &nvalues) != 0)
        ret = 0;
    else if (GCFStrArray_GetNumOfItems(types, &ntypes) != 0)
        ret = 0;
    else if (nnames != nvalues)
        ret = 0;
    else if (nnames != ntypes)
        ret = 0;
    else {
        i = 0;
        StarRec_PAL_sprintf(sql, s_selectDistinct, column, table);
        if (nnames != 0)
            StarRec_PAL_sprintf(sql, s_where, sql);
        for (; i < nnames; i++) {
            if (GCFStrArray_Get(names, i, &name) != 0 || GCFStrArray_Get(values, i, &value) != 0
                || GCFStrArray_Get(types, i, &type) != 0) {
                ret = 0;
                i = nnames;
            } else {
                if (i != 0)
                    StarRec_PAL_sprintf(sql, s_and, sql);
                if (StarRec_PAL_strcmp(type, s_numeric) == 0)
                    StarRec_PAL_sprintf(sql, s_eqNum, sql, name, value);
                else
                    StarRec_PAL_sprintf(sql, s_eqStr, sql, name, value);
            }
        }
        if (ret == 1) {
            StarRec_PAL_sprintf(sql, s_end, sql);
            if (Unidb_GetTable(*db, sql, &res, &nrow, &ncol, &err) == 0) {
                if (nrow != 0 && size >= StarRec_PAL_strlen(res[ncol]))
                    StarRec_PAL_strcpy(buf, res[ncol]);
                else
                    ret = 0;
            } else {
                ret = 0;
                DataBase_FreeResult(&err);
            }
            Unidb_FreeResult(*db, res);
        }
    }
    return ret;
}
