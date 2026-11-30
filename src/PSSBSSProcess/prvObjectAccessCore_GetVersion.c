/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OACore {
    int id;
    int f4;
    void *mutex;
};

int Unidb_GetTable(int id, const char *sql, char ***result, int *nrow, int *ncol, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **result) __asm__("FUN_080b4ef8");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");
void ObjectAccessCore_SetError(struct OACore *core, const char *msg) __asm__("FUN_080794b0");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");

extern const char msg_waitFailed[] __asm__("s_082868c4");
extern const char sql_version[] __asm__("s_082862fc");

int prvObjectAccessCore_GetVersion(struct OACore *core, int *ver) __asm__("FUN_080799c0");

int prvObjectAccessCore_GetVersion(struct OACore *core, int *ver)
{
    int ret = 1;
    int ncol;
    char *err;
    char **result;
    int nrow;

    nrow = 0;
    ncol = 0;
    result = 0;
    err = 0;

    if (core == 0)
        ret = 4;
    else if (ver == 0)
        ret = 4;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0) {
        ObjectAccessCore_SetError(core, msg_waitFailed);
        ret = 7;
    } else {
        if (Unidb_GetTable(core->id, sql_version, &result, &nrow, &ncol, &err) != 0) {
            ret = 8;
            ObjectAccessCore_FreeResult(&err);
        } else {
            if (nrow == 1 && ncol == 3) {
                ver[0] = StarRec_PAL_atoi32(result[ncol]);
                ver[1] = StarRec_PAL_atoi32(result[ncol + 1]);
                ver[2] = StarRec_PAL_atoi32(result[ncol + 2]);
            } else
                ret = 7;
            Unidb_FreeTable(result);
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
