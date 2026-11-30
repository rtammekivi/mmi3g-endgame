/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080490f4");
int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");

int smlp_GetField(const char *buf, const char *key, const char **val, int *len) __asm__("FUN_080b2174");

int smlp_GetField(const char *buf, const char *key, const char **val, int *len)
{
    const char *p = 0;

    if (buf == 0)
        return -1;
    if (key == 0)
        return -1;
    if (val == 0)
        return -1;
    if (len == 0)
        return -1;
    *val = p;
    *len = 0;
    p = StarRec_PAL_strstr(buf, key);
    if (p != 0) {
        p += StarRec_PAL_strlen(key);
        while (p[*len] != 0) {
            if (p[*len] == 13 && p[*len + 1] == 10) {
                *val = p;
                return *len;
            }
            (*len)++;
        }
        *len = 0;
    }
    return *len;
}
