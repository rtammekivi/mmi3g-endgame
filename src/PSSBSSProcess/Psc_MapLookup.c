/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PscMap {
    int key;
    int val;
};

int Psc_MapLookup(int key, const struct PscMap *m) __asm__("FUN_08180768");

int Psc_MapLookup(int key, const struct PscMap *m)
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
