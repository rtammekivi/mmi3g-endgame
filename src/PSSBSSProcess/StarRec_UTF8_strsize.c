/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
int StarRec_UTF8_strsize(const char *s)
{
    int n = 0;

    if (s == 0)
        return 0;
    while (*s != '\0') {
        n++;
        s++;
    }
    return n + 1;
}
