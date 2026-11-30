/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
extern const char itostr_chars[] __asm__("s_083a08fc");

int itostr(int value, char **out)
{
    int len = 0;
    int v;
    char *p;

    if (out == 0 || *out != 0)
        return 0;
    if (value < 0)
        len = 1;
    v = value;
    do {
        len++;
        v /= 10;
    } while (v != 0);
    *out = internStarRec_PAL_calloc(len + 1, 1);
    if (*out == 0)
        return 0;
    p = *out + len - 1;
    v = value;
    do {
        if (v < 0)
            *p = itostr_chars[-(v % 10)];
        else
            *p = *(v % 10 + itostr_chars);
        p--;
        v /= 10;
    } while (v != 0);
    if (value < 0)
        *p = '-';
    (*out)[len] = v;
    return 1;
}
