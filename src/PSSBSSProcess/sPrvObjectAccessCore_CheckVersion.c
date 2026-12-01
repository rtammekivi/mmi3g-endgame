/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OACore {
    void *db;
    char pad04[0x1c - 0x04];
    void (*notify)(void *ctx, int type, const char *msg);
    void *ctx;
};

struct OAVersion {
    int major;
    int minor;
    int revision;
};

int Unidb_GetTable(void *db, const char *sql, char ***res, int *rows, int *cols, char **err) __asm__("FUN_080b4738");
void Unidb_FreeTable(char **res) __asm__("FUN_080b4ef8");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");

extern const char s_selectVersion[] __asm__("s_082862fc");
extern const char s_incompatible[] __asm__("s_08286350");

int sPrvObjectAccessCore_CheckVersion(struct OACore *db, const struct OAVersion ver) __asm__("FUN_08079360");

int sPrvObjectAccessCore_CheckVersion(struct OACore *db, const struct OAVersion ver)
{
    char msg[256];
    int ret = 1;
    int nrow = 0;
    int ncol = 0;
    int minor = 0;
    int major = 0;
    char **table = 0;
    char *err = 0;
    int revision = 0;

    if (db == 0)
        ret = 4;
    else if (Unidb_GetTable(db->db, s_selectVersion, &table, &nrow, &ncol, &err) != 0) {
        ret = 8;
        ObjectAccessCore_FreeResult(&err);
    } else {
        if (nrow == 1 && ncol == 3) {
            major = StarRec_PAL_atoi32(table[ncol]);
            minor = StarRec_PAL_atoi32(table[ncol + 1]);
            revision = StarRec_PAL_atoi32(table[ncol + 2]);
            if (major != ver.major) {
                StarRec_PAL_sprintf(msg, s_incompatible, major, minor, revision);
                if (db->notify != 0)
                    db->notify(db->ctx, 0, msg);
                ret = 9;
            }
        } else
            ret = 8;
        Unidb_FreeTable(table);
    }
    return ret;
}
