/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ObjectAccessCmplxField {
    int type;
    char name[256];
    int fieldType;
};

struct ObjectAccessCore {
    void *db;
    void *f4;
    void *mutex;
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");

extern const char oa_emptySql[] __asm__("d_082812ed+3");
extern const char oa_sqlCmplxFields[] __asm__("s_082814f0");


int sObjectAccessCore_CmplxType_GetFields(struct ObjectAccessCore *core, int type, struct ObjectAccessCmplxField **fields,
                                          int *count) __asm__("FUN_08073c3c");

int sObjectAccessCore_CmplxType_GetFields(struct ObjectAccessCore *core, int type, struct ObjectAccessCmplxField **fields,
                                          int *count)
{
    char sql[512];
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
    sql[0] = oa_emptySql[0];
    memset(sql + 1, 0, sizeof(sql) - 1);
    if (core == 0)
        ret = 4;
    else if (fields == 0)
        ret = 4;
    else if (*fields != 0)
        ret = 4;
    else if (count == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else {
        StarRec_PAL_sprintf(sql, oa_sqlCmplxFields, type);
        if (Unidb_GetTable(core->db, sql, &res, &rows, &cols, &err) != 0) {
            ret = 8;
            ObjectAccessCore_FreeResult(&err);
        } else {
            if (cols == 3) {
                *count = rows;
                if (rows > 0) {
                    if ((*fields = internStarRec_PAL_calloc(rows, sizeof(struct ObjectAccessCmplxField))) == 0)
                        ret = 6;
                    else
                        for (i = 1; i <= rows; i++) {
                            (*fields)[i - 1].type = StarRec_PAL_atoi32(res[i * cols]);
                            StarRec_PAL_strncpy((*fields)[i - 1].name, res[i * cols + 1], 255);
                            (*fields)[i - 1].fieldType = StarRec_PAL_atoi32(res[i * cols + 2]);
                        }
                }
            } else if (cols == 0)
                *count = 0;
            else
                ret = 8;
            Unidb_FreeTable(res);
        }
    }
    return ret;
}

int ObjectAccessCore_CmplxType_GetFields(struct ObjectAccessCore *core, int type, struct ObjectAccessCmplxField **fields,
                                         int *count) __asm__("FUN_08073e2c");

int ObjectAccessCore_CmplxType_GetFields(struct ObjectAccessCore *core, int type, struct ObjectAccessCmplxField **fields,
                                         int *count)
{
    int ret = 4;

    if (core == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        ret = sObjectAccessCore_CmplxType_GetFields(core, type, fields, count);
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
