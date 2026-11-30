/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int dproto_MemCompare(const char *a, int alen, const char *b, int blen) __asm__("FUN_080aec88");

int dproto_MemCompare(const char *a, int alen, const char *b, int blen)
{
    int i;

    if (alen != blen)
        return -1;
    for (i = 0; i < alen; i++)
        if (a[i] != b[i])
            return -1;
    return 0;
}
