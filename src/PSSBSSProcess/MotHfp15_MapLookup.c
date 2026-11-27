/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MotHfp15Map {
    int key;
    int val;
};

int MotHfp15_MapLookup(int key, const struct MotHfp15Map *m) __asm__("FUN_08192f98");

int MotHfp15_MapLookup(int key, const struct MotHfp15Map *m)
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
