/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
int fk_get_pair(void *o, int *a, int *b) __asm__("FUN_0822e000");

int fk_pair_ok(void *o, int &ok) __asm__("FUN_08175f80");

int fk_pair_ok(void *o, int &ok)
{
    int a, b;
    int hr = fk_get_pair(o, &a, &b);
    int x = hr >= 0;
    if (x)
        x = 1;
    ok = x;
    return hr;
}
