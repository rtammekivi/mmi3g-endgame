/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct OACore {
    int f0;
    int state;
    int f8;
    int fc;
    const char *error;
};

extern const char s_noError[] __asm__("s_082869c0");

int ObjectAccessCore_GetError(struct OACore *db, const char **out) __asm__("FUN_0807a01c");

int ObjectAccessCore_GetError(struct OACore *db, const char **out)
{
    int ret = 1;

    if (db == 0)
        ret = 4;
    else if (out == 0)
        ret = 4;
    else if (db->error == 0)
        *out = s_noError;
    else
        *out = db->error;
    return ret;
}
