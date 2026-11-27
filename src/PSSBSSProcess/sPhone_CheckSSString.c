/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
int sPhone_CheckSSString(const char *s) __asm__("FUN_08121c80");

int sPhone_CheckSSString(const char *s)
{
    int ret = 0;

    while (*s == ' ')
        s++;
    if (*s == '*' || *s == '#') {
        s++;
        if (*s == '*' || *s == '#')
            s++;
        while (*s != '#' && *s != 0)
            s++;
        ret = *s == '#' ? 1 : -1;
    }
    return ret;
}
