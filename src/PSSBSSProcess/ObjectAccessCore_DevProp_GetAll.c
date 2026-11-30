/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ObjectAccessCore {
    void *db;
    void *f4;
    void *mutex;
};

struct ObjectAccessDevProp {
    int id;
    int device;
    char name[64];
    char value[64];
};

void *memset(void *d, int c, unsigned int n) __asm__("FUN_08048230");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");
int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");
int ObjectAccessCore_Device_IsExisting(struct ObjectAccessCore *core, int id) __asm__("FUN_08074aa0");

extern const char oa_emptySql[] __asm__("d_08281e92+2");
extern const char oa_sqlDevPropAll[] __asm__("s_08282404");

int ObjectAccessCore_DevProp_GetAll(struct ObjectAccessCore *core, int device, struct ObjectAccessDevProp **props,
                                    int *count) __asm__("FUN_08074f14");

int ObjectAccessCore_DevProp_GetAll(struct ObjectAccessCore *core, int device, struct ObjectAccessDevProp **props,
                                    int *count)
{
    char sql[512];
    int ret;
    int cols;
    char *err;
    char **res;
    int rows;
    struct ObjectAccessDevProp *p;
    int i;

    err = 0;
    res = 0;
    sql[0] = oa_emptySql[0];
    memset(sql + 1, 0, sizeof(sql) - 1);
    rows = 0;
    cols = 0;
    if (core == 0)
        ret = 4;
    else if (props == 0)
        ret = 4;
    else if (*props != 0)
        ret = 4;
    else if (count == 0)
        ret = 4;
    else if (core->f4 == 0)
        ret = 13;
    else if (StarRec_PAL_MutexWait(core->mutex) != 0)
        ret = 7;
    else {
        if ((ret = ObjectAccessCore_Device_IsExisting(core, device)) == 1) {
            StarRec_PAL_sprintf(sql, oa_sqlDevPropAll, device);
            if (Unidb_GetTable(core->db, sql, &res, &rows, &cols, &err) != 0) {
                ret = 8;
                ObjectAccessCore_FreeResult(&err);
            } else {
                if (cols == 4) {
                    *count = rows;
                    if (rows > 0) {
                        if ((p = internStarRec_PAL_calloc(rows, sizeof(struct ObjectAccessDevProp))) == 0)
                            ret = 6;
                        else {
                            for (i = 1; i <= rows; i++) {
                                p[i - 1].id = StarRec_PAL_atoi32(res[i * cols]);
                                p[i - 1].device = StarRec_PAL_atoi32(res[i * cols + 1]);
                                StarRec_PAL_strncpy(p[i - 1].name, res[i * cols + 2], 63);
                                StarRec_PAL_strncpy(p[i - 1].value, res[i * cols + 3], 63);
                            }
                            *props = p;
                        }
                    }
                } else if (cols == 0)
                    *count = 0;
                else
                    ret = 7;
                Unidb_FreeTable(res);
            }
        }
        if (StarRec_PAL_MutexSignal(core->mutex) != 0)
            ret = 7;
    }
    return ret;
}
