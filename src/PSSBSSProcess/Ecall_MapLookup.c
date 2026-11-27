/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct EcallMap {
    int key;
    int val;
};

int Ecall_MapLookup(int key, const struct EcallMap *m) __asm__("FUN_0819f1c0");

int Ecall_MapLookup(int key, const struct EcallMap *m)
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
