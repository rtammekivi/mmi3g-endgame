/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");

int GPhoneParse_Int(char **p, int *status, int *out, char c) __asm__("FUN_08163af8");

int GPhoneParse_Int(char **p, int *status, int *out, char c)
{
    int neg = 0;
    int ret;

    if (*status != 1)
        return 0;
    if (**p == '-') {
        (*p)++;
        neg = 1;
    } else if (**p == '+')
        (*p)++;
    ret = GPhoneParse_UInt(p, status, out, c);
    if (*status == 1 && neg)
        *out = -*out;
    return ret;
}
