/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
int fk_get_pair(void *o, int *a, int *b) __asm__("FUN_0822e000");

void fk_pair_ok(void *o, int *ok) __asm__("FUN_08175f80");

void fk_pair_ok(void *o, int *ok)
{
    int v[2];
    *ok = fk_get_pair(o, &v[0], &v[1]) >= 0;
}
