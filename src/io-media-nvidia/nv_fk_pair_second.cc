/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
int fk_get_pair(void *o, int *a, int *b) __asm__("FUN_0822e000");

int fk_pair_second(void *o, int &out) __asm__("FUN_08176600");

int fk_pair_second(void *o, int &out)
{
    int a, b;
    int hr = fk_get_pair(o, &a, &b);
    bool ok = hr >= 0;
    if (ok)
        out = b;
    return hr;
}
