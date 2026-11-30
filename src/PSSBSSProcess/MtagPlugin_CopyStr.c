/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");

int MtagPlugin_CopyStr(char *dst, unsigned int size, const char *src) __asm__("FUN_080a6a4c");

int MtagPlugin_CopyStr(char *dst, unsigned int size, const char *src)
{
    unsigned int n;

    if (dst == 0)
        return -1;
    if (src == 0)
        return -1;
    if (size == 0)
        return -1;
    n = StarRec_PAL_strlen(src);
    if (n > size)
        return -1;
    StarRec_PAL_strncpy(dst, src, size);
    return n;
}
