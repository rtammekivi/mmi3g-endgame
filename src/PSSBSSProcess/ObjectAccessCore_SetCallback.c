/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OACore {
    int f0[7];
    void *cb;
    void *ctx;
};

int ObjectAccessCore_SetCallback(struct OACore *db, void *cb, void *ctx) __asm__("FUN_0807a470");

int ObjectAccessCore_SetCallback(struct OACore *db, void *cb, void *ctx)
{
    int ret = 1;

    if (db == 0)
        ret = 4;
    else {
        db->cb = cb;
        db->ctx = ctx;
    }
    return ret;
}
