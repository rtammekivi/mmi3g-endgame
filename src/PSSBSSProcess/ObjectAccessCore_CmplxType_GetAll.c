/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ObjectAccessCmplxType {
    int id;
    char name[256];
};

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
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

extern const char oa_sqlCmplxTypeAll[] __asm__("s_082812c0");

int ObjectAccessCore_CmplxType_GetAll(struct ObjectAccessCore *core, struct ObjectAccessCmplxType **ids, int *count) __asm__("FUN_08073af4");

int ObjectAccessCore_CmplxType_GetAll(struct ObjectAccessCore *core, struct ObjectAccessCmplxType **ids, int *count)
{
    int ret = 1;
    int cols;
    char *err;
    char **res;
    int rows;
    int i;

    rows = 0;
    cols = 0;
    res = 0;
    err = 0;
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
        if (Unidb_GetTable(core->db, oa_sqlCmplxTypeAll, &res, &rows, &cols, &err) != 0) {
            ret = 8;
            ObjectAccessCore_FreeResult(&err);
        } else {
            if (cols == 2) {
                *count = rows;
                if (rows > 0) {
                    if ((*ids = internStarRec_PAL_calloc(rows, sizeof(struct ObjectAccessCmplxType))) == 0)
                        ret = 6;
                    else
                        for (i = 1; i <= rows; i++) {
                            (*ids)[i - 1].id = StarRec_PAL_atoi32(res[i * cols]);
                            StarRec_PAL_strncpy((*ids)[i - 1].name, res[i * cols + 1], 255);
                        }
                }
            } else if (cols == 0)
                *count = 0;
            else
                ret = 8;
            Unidb_FreeTable(res);
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
