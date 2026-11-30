/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OACore {
    int id;
    int state;
    void *mutex;
};

int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int Unidb_GetTable(int id, const char *sql, char ***result, int *nrow, int *ncol, char **err) __asm__("FUN_080b4738");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

int ObjectAccessCore_GetTable(struct OACore *db, const char *sql, char ***result, int *nrow, int *ncol) __asm__("FUN_0807a354");

int ObjectAccessCore_GetTable(struct OACore *db, const char *sql, char ***result, int *nrow, int *ncol)
{
    int ret = 1;
    char *err = 0;

    if (db == 0)
        ret = 4;
    else if (result == 0)
        ret = 4;
    else if (nrow == 0)
        ret = 4;
    else if (ncol == 0)
        ret = 4;
    else if (db->state == 0)
        ret = 13;
    else if (StarRec_PAL_MutexWait(db->mutex) != 0)
        ret = 7;
    else {
        if (Unidb_GetTable(db->id, sql, result, nrow, ncol, &err) != 0) {
            ret = 8;
            ObjectAccessCore_FreeResult(&err);
        } else if (*nrow > 0 && *ncol > 0)
            *nrow = *nrow + 1;
        if (StarRec_PAL_MutexSignal(db->mutex) != 0)
            ret = 7;
    }
    return ret;
}
