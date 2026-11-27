/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
char *sDA_StrToUpper(char *s, int n) __asm__("FUN_080bc64c");

char *sDA_StrToUpper(char *s, int n)
{
    int i = 0;

    if (s != 0)
        while (*s != 0 && i < n) {
            if (*s >= 'a' && *s <= 'z')
                *s -= 32;
            s++;
            i++;
        }
    return s;
}
