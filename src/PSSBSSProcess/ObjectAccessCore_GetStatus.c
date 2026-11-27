/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OACore {
    int f0;
    int state;
};

int ObjectAccessCore_GetStatus(struct OACore *db) __asm__("FUN_0807a330");

int ObjectAccessCore_GetStatus(struct OACore *db)
{
    int ret = 1;

    if (db == 0)
        ret = 4;
    else if (db->state != 1)
        ret = 13;
    return ret;
}
