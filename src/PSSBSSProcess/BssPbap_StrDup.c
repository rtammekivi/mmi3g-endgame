/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *internStarRec_PAL_calloc(unsigned int n, unsigned int size) __asm__("FUN_08046d14");
char *StarRec_PAL_strncpy(char *d, const char *s, unsigned int n) __asm__("FUN_08048c40");

int BssPbap_StrDup(const char *s, char **out, unsigned int *len) __asm__("FUN_081bc3fc");

int BssPbap_StrDup(const char *s, char **out, unsigned int *len)
{
    int ok = 0;
    unsigned int n;
    char *p;

    if (s != 0) {
        n = StarRec_PAL_strlen(s);
        p = internStarRec_PAL_calloc(n + 1, 1);
        if (p != 0) {
            StarRec_PAL_strncpy(p, s, n);
            ok = 1;
            if (out != 0)
                *out = p;
            if (len != 0)
                *len = n;
        }
    }
    return ok;
}
