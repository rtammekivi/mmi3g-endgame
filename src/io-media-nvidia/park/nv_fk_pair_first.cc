/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
int fk_get_pair(void *o, int *a, int *b) __asm__("FUN_0822e000");

void fk_pair_first(void *o, int &out) __asm__("FUN_081762c0");

void fk_pair_first(void *o, int &out)
{
    int a, b;
    bool ok = fk_get_pair(o, &a, &b) >= 0;
    if (ok)
        out = a;
}
