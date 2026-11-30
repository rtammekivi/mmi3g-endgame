/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ObjectAccessCore {
    void *db;
    void *f4;
    void *mutex;
};

int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

extern const char oa_sqlDevGroupIDs[] __asm__("s_08281810");

int ObjectAccessCore_DevGroup_GetIDs(struct ObjectAccessCore *core, int **ids, int *count) __asm__("FUN_08074134");

int ObjectAccessCore_DevGroup_GetIDs(struct ObjectAccessCore *core, int **ids, int *count)
{
    int ret = 1;
    int cols;
    char *err = 0;
    char **res = 0;
    int rows = 0;
    int i;

    cols = 0;
    if (core == 0)
        ret = 4;
    else if (ids == 0)
        ret = 4;
    else if (*ids != 0)
        ret = 4;
    else if (count == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        if (Unidb_GetTable(core->db, oa_sqlDevGroupIDs, &res, &rows, &cols, &err) != 0) {
            ret = 8;
            ObjectAccessCore_FreeResult(&err);
        } else {
            if (cols == 1) {
                *count = rows;
                if (rows > 0) {
                    i = 0;
                    if ((*ids = internStarRec_PAL_calloc(rows, 4)) == 0)
                        ret = 6;
                    else
                        while (i < rows) {
                            (*ids)[i] = StarRec_PAL_atoi32(res[i + 1]);
                            i++;
                        }
                }
            } else if (cols == 0)
                *count = 0;
            else
                ret = 7;
            Unidb_FreeTable(res);
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
