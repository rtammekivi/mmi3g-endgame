/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct AppleIphoneMap {
    int key;
    int val;
};

int AppleIphone_MapLookup(int key, const struct AppleIphoneMap *m) __asm__("FUN_0819c250");

int AppleIphone_MapLookup(int key, const struct AppleIphoneMap *m)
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
