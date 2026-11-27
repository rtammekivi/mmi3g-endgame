/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

struct ATMap {
    int key;
    const char *str;
};

const char *AT_MapLookup(const struct ATMap *m, int key) __asm__("FUN_08119898");

const char *AT_MapLookup(const struct ATMap *m, int key)
{
    if (m == 0)
        return 0;
    for (; m->str != 0; m++)
        if (m->key == key)
            break;
    return m->str;
}
