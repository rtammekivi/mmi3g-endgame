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
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");

extern const char s_mutexSignalFailed[] __asm__("s_08286990");

int ObjectAccessCore_Rollback(struct OACore *db, const char *name) __asm__("FUN_08079f9c");

int ObjectAccessCore_Rollback(struct OACore *db, const char *name)
{
    unsigned int n = 0;
    int ret = 4;

    if (ObjectAccessCore_FreeName(db) != 0) {
        do {
            ret = prvObjectAccessCore_Transaction(db, name, 2);
            n++;
        } while (ret != 1 && n <= 2);
        if (StarRec_PAL_MutexSignal(db ? db->mutex : 0) != 0) {
            ObjectAccessCore_SetError(db, s_mutexSignalFailed);
            ret = 7;
        }
    }
    return ret;
}
