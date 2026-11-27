/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MotMap {
    int key;
    int val;
};

int Mot_MapLookup(int key, const struct MotMap *m) __asm__("FUN_0819074c");

int Mot_MapLookup(int key, const struct MotMap *m)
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
