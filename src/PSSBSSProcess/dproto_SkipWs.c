/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int dproto_SkipWs(const char *s, int len, const char **out, int *outlen) __asm__("FUN_080af00c");

int dproto_SkipWs(const char *s, int len, const char **out, int *outlen)
{
    int i;

    if (out == 0 || outlen == 0)
        return -2;
    if (s == 0) {
        *out = s;
        *outlen = (int)s;
        return -1;
    }
    *out = s;
    *outlen = len;
    for (i = 0; len > i; i++) {
        switch (s[i]) {
        case '\t':
        case ' ':
            (*out)++;
            (*outlen)--;
            break;
        default:
            return 0;
        }
    }
    return -1;
}
