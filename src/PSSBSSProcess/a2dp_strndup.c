/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strncpy(char *dst, const char *src, unsigned int n) __asm__("FUN_08048c40");

char *a2dp_strndup(const char *src, unsigned int n) __asm__("FUN_08203578");

char *a2dp_strndup(const char *src, unsigned int n)
{
    char *p = 0;

    if (src != 0) {
        if (n != 0) {
            p = internStarRec_PAL_calloc(n + 1, 1);
            StarRec_PAL_strncpy(p, src, n);
        }
    }
    return p;
}
