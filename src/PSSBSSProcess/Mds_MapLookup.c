/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MdsMap {
    int key;
    int val;
};

int Mds_MapLookup(int key, const struct MdsMap *m) __asm__("FUN_08178820");

int Mds_MapLookup(int key, const struct MdsMap *m)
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
