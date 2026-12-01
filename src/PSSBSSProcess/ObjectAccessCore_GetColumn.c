/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OACore {
    int id;
};

struct OACore *ObjectAccessCore_FreeName(struct OACore *db) __asm__("FUN_08079480");
int Unidb_GetTable(int id, const char *sql, char ***result, int *nrow, int *ncol, char **err) __asm__("FUN_080b4738");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

int ObjectAccessCore_GetColumn(struct OACore *db, const char *sql, char ***result, int *nrow) __asm__("FUN_08079aac");

int ObjectAccessCore_GetColumn(struct OACore *db, const char *sql, char ***result, int *nrow)
{
    register int ret __asm__("r12") = 4;
    int ncol;
    char *err;

    err = 0;
    ncol = 0;
    if (ObjectAccessCore_FreeName(db) == 0)
        ;
    else if (sql == 0)
        ;
    else if (result == 0)
        ;
    else if (*result != 0)
        ;
    else if (nrow == 0)
        ;
    else if (Unidb_GetTable(db ? db->id : 0, sql, result, nrow, &ncol, &err) != 0) {
        ret = 8;
        ObjectAccessCore_FreeResult(&err);
    } else if (ncol <= 1)
        ret = 1;
    else
        ret = 8;
    return ret;
}
