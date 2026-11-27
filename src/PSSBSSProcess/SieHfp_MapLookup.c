/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SieHfpMap {
    int key;
    int val;
};

int SieHfp_MapLookup(int key, const struct SieHfpMap *m) __asm__("FUN_0818820c");

int SieHfp_MapLookup(int key, const struct SieHfpMap *m)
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
