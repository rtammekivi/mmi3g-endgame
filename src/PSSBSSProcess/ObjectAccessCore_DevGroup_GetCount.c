/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ObjectAccessCore {
    void *db;
    void *f4;
    void *mutex;
};

int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

extern const char oa_sqlDevGroupCountAll[] __asm__("s_0828158c");

int ObjectAccessCore_DevGroup_GetCount(struct ObjectAccessCore *core, int *count) __asm__("FUN_08073e9c");

int ObjectAccessCore_DevGroup_GetCount(struct ObjectAccessCore *core, int *count)
{
    int ret = 1;
    char **res = 0;
    char *err = 0;
    int rows = 0;
    int cols = 0;

    if (core == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (count == 0)
        ret = 4;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        if (Unidb_GetTable(core->db, oa_sqlDevGroupCountAll, &res, &rows, &cols, &err) != 0) {
            ret = 8;
            ObjectAccessCore_FreeResult(&err);
        } else {
            if (rows == 1 && cols == 1)
                *count = StarRec_PAL_atoi32(res[1]);
            else
                ret = 8;
            Unidb_FreeTable(res);
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
