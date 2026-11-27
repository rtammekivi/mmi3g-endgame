/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

void AT_MaskToList(unsigned int mask, const int *tab, char n, int *out) __asm__("FUN_081178b4");

void AT_MaskToList(unsigned int mask, const int *tab, char n, int *out)
{
    char i;

    for (i = 0; i < n; i++) {
        if (mask & (1 << i))
            *out++ = tab[i];
    }
}
