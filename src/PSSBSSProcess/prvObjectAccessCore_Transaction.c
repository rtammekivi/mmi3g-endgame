/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OACore {
    void *db;
    int state;
    void *lock;
    void *mutex;
    char *error;
};

struct OACore *ObjectAccessCore_FreeName(struct OACore *db) __asm__("FUN_08079480");
void ObjectAccessCore_SetError(struct OACore *db, const char *msg) __asm__("FUN_080794b0");
void ObjectAccessCore_FreeResult(char **res) __asm__("FUN_08079334");
void *memset(void *d, int c, unsigned n) __asm__("FUN_08048230");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");
int Unidb_Exec(void *db, const char *sql, char **err) __asm__("FUN_080b46d4");

extern const char s_empty[] __asm__("d_08286430");
extern const char s_badName[] __asm__("s_08286630");
extern const char s_mutexWaitFailed[] __asm__("s_0828667c");
extern const char s_begin[] __asm__("s_082866d0");
extern const char s_commit[] __asm__("s_082866f0");
extern const char s_rollback[] __asm__("s_08286708");

int prvObjectAccessCore_Transaction(struct OACore *db, const char *name, unsigned int how) __asm__("FUN_080795f4");

int prvObjectAccessCore_Transaction(struct OACore *db, const char *name, unsigned int how)
{
    int ret = 1;
    char *err = 0;
    char sql[512];

    sql[0] = s_empty[0];
    memset(sql + 1, 0, 511);
    if (ObjectAccessCore_FreeName(db) == 0)
        ret = 4;
    else if (name == 0) {
        ObjectAccessCore_SetError(db, s_badName);
        ret = 4;
    } else if (StarRec_PAL_MutexWait(db ? db->lock : 0) != 0) {
        ObjectAccessCore_SetError(db, s_mutexWaitFailed);
        ret = 7;
    } else {
        switch (how) {
        case 0:
            StarRec_PAL_sprintf(sql, s_begin, name);
            break;
        case 1:
            StarRec_PAL_sprintf(sql, s_commit, name);
            break;
        case 2:
            StarRec_PAL_sprintf(sql, s_rollback, name);
            break;
        default:
            ret = 4;
            break;
        }
        if (ret == 1) {
            if (Unidb_Exec(db ? db->db : 0, sql, &err) != 0) {
                ObjectAccessCore_SetError(db, err);
                ret = 8;
                ObjectAccessCore_FreeResult(&err);
            }
        }
        if (StarRec_PAL_MutexSignal(db ? db->lock : 0) != 0)
            ret = 7;
    }
    return ret;
}
