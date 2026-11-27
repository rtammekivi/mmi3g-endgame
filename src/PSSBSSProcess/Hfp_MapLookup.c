/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct HfpMap {
    int key;
    int val;
};

int Hfp_MapLookup(int key, const struct HfpMap *m) __asm__("FUN_0816f3d0");

int Hfp_MapLookup(int key, const struct HfpMap *m)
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
