/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OACore {
    int id;
};

int Unidb_GetTable(int id, const char *sql, char ***result, int *nrow, int *ncol, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **result) __asm__("FUN_080b4ef8");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");

int ObjectAccessCore_Exists(struct OACore *db, const char *sql) __asm__("FUN_08079be4");

int ObjectAccessCore_Exists(struct OACore *db, const char *sql)
{
    int ret = 1;
    int ncol;
    char *err;
    char **result;
    int nrow;
    int n;

    err = 0;
    result = 0;
    nrow = 0;
    ncol = 0;

    if (db == 0)
        ret = 4;
    else if (Unidb_GetTable(db->id, sql, &result, &nrow, &ncol, &err) != 0) {
        ret = 8;
        ObjectAccessCore_FreeResult(&err);
    } else {
        if (nrow == 1 && ncol == 1) {
            n = StarRec_PAL_atoi32(result[1]);
            if (n == 1)
                ;
            else if (n == 0)
                ret = 10;
            else
                ret = 7;
        } else
            ret = 7;
        Unidb_FreeTable(result);
    }
    return ret;
}
