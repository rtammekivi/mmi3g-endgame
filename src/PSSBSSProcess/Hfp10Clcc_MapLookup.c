/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp10ClccMap {
    int key;
    int val;
};

int Hfp10Clcc_MapLookup(int key, const struct Hfp10ClccMap *m) __asm__("FUN_081964a8");

int Hfp10Clcc_MapLookup(int key, const struct Hfp10ClccMap *m)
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
