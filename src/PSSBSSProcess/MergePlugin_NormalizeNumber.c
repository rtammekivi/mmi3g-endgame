/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
char *StarRec_PAL_strncpy(char *d, const char *s, int n) __asm__("FUN_08048c40");
int MergePlugin_SplitNumber(const char *s, char *a, int na, char *b, int nb) __asm__("FUN_080a88d0");
int MergePlugin_StripNumber(const char *s, char *d, int n) __asm__("FUN_080a8814");

char *MergePlugin_NormalizeNumber(const char *src, char *dst, int n) __asm__("FUN_080a8aa0");

char *MergePlugin_NormalizeNumber(const char *src, char *dst, int n)
{
    char a[64];
    char b[64];
    char c[64];

    if (n != 0 && src != 0 && dst != 0) {
        if (MergePlugin_SplitNumber(src, a, 64, c, 64) == 1) {
            StarRec_PAL_strncpy(dst, c, n);
            if (MergePlugin_StripNumber(dst, b, 64) == 1)
                StarRec_PAL_strncpy(dst, b, n);
            else
                StarRec_PAL_strncpy(dst, src, n);
        } else
            StarRec_PAL_strncpy(dst, src, n);
        return dst;
    }
    return 0;
}
