/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp15Map {
    int key;
    int val;
};

int Hfp15_MapLookup(int key, const struct Hfp15Map *m) __asm__("FUN_0818b404");

int Hfp15_MapLookup(int key, const struct Hfp15Map *m)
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
