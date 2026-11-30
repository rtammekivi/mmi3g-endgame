/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int dproto_TrimLen(const char *s, int len) __asm__("FUN_080af114");

int dproto_TrimLen(const char *s, int len)
{
    int n;
    int i;

    if (!s)
        return -1;
    n = len;
    for (i = len; i > 0; i--) {
        if (s[i - 1] == '\t') {
        } else if (s[i - 1] != ' ')
            return n;
        n--;
    }
    return n;
}
