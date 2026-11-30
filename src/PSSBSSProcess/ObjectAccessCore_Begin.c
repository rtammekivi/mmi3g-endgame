/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OACore {
    int f0;
    int state;
    int f8;
    void *mutex;
    char *error;
};

struct OACore *ObjectAccessCore_FreeName(struct OACore *db) __asm__("FUN_08079480");
void ObjectAccessCore_SetError(struct OACore *db, const char *msg) __asm__("FUN_080794b0");
int prvObjectAccessCore_Transaction(struct OACore *db, const char *name, int how) __asm__("FUN_080795f4");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");

extern const char s_mutexWaitFailed[] __asm__("s_08286960");

int ObjectAccessCore_Begin(struct OACore *db, const char *name) __asm__("FUN_08079ec4");

int ObjectAccessCore_Begin(struct OACore *db, const char *name)
{
    int ret;

    if (ObjectAccessCore_FreeName(db) == 0)
        ret = 4;
    else if (StarRec_PAL_MutexWait(db->mutex) != 0) {
        ObjectAccessCore_SetError(db, s_mutexWaitFailed);
        ret = 7;
    } else
        ret = prvObjectAccessCore_Transaction(db, name, 0);
    return ret;
}
