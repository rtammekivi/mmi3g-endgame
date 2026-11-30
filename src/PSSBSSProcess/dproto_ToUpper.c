/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
char *dproto_ToUpper(char *s, int n) __asm__("FUN_080af064");

char *dproto_ToUpper(char *s, int n)
{
    int i = 0;

    if (s != 0) {
        while (*s != 0 && i < n) {
            if (*s >= 'a' && *s <= 'z')
                *s = *s - 32;
            s++;
            i++;
        }
    }
    return s;
}
