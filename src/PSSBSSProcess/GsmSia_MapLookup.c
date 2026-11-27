/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GsmSiaMap {
    int key;
    int val;
};

int GsmSia_MapLookup(int key, const struct GsmSiaMap *m) __asm__("FUN_0817d2f8");

int GsmSia_MapLookup(int key, const struct GsmSiaMap *m)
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
