/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct IphoneMap {
    int key;
    int val;
};

int Iphone_MapLookup(int key, const struct IphoneMap *m) __asm__("FUN_0819977c");

int Iphone_MapLookup(int key, const struct IphoneMap *m)
{
    int ret = 0;
    int k;
    int v;

    goto test;
loop:
    if (k == key) {
        ret = v;
        goto out;
    }
    m++;
test:
    if ((k = m->key) != 0 && (v = m->val) != 0)
        goto loop;
out:
    return ret;
}
