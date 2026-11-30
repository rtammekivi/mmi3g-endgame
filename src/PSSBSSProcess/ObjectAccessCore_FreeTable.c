/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OACore {
    int id;
    int state;
    void *mutex;
};

int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
void Unidb_FreeTable(char **result) __asm__("FUN_080b4ef8");

int ObjectAccessCore_FreeTable(struct OACore *db, char **result) __asm__("FUN_0807a40c");

int ObjectAccessCore_FreeTable(struct OACore *db, char **result)
{
    int ret = 1;

    if (db == 0)
        ret = 4;
    else if (result == 0)
        ret = 4;
    else if (db->state == 0)
        ret = 13;
    else if (StarRec_PAL_MutexWait(db->mutex) != 0)
        ret = 7;
    else {
        Unidb_FreeTable(result);
        if (StarRec_PAL_MutexSignal(db->mutex) != 0)
            ret = 7;
    }
    return ret;
}
