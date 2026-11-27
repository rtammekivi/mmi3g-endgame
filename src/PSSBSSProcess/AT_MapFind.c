/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

struct ATMap {
    int key;
    const char *str;
};

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

int AT_MapFind(const struct ATMap *m, const char *str) __asm__("FUN_0811affc");

int AT_MapFind(const struct ATMap *m, const char *str)
{
    if (m == 0 || str == 0)
        return 0;
    for (; m->str != 0; m++)
        if (StarRec_PAL_strcmp(m->str, str) == 0)
            break;
    return m->key;
}
