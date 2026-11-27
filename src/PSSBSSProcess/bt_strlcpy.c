/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
char *bt_strlcpy(char *dst, const char *src, int n) __asm__("FUN_08200e88");

char *bt_strlcpy(char *dst, const char *src, int n)
{
    char *ret = dst;

    if (n > 0) {
        n--;
        while (n-- != 0) {
            if ((*dst = *src) == 0)
                break;
            dst++;
            src++;
        }
        *dst = 0;
    }
    return ret;
}
