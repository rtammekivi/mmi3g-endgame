/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");

int MergePlugin_StripNumber(const char *s, char *d, unsigned int n) __asm__("FUN_080a8814");

int MergePlugin_StripNumber(const char *s, char *d, unsigned int n)
{
    int ret = 1;
    register unsigned int j __asm__("r8") = 0;
    unsigned int len;
    unsigned int i;

    if (s != 0 && n != 0 && d != 0) {
        len = StarRec_PAL_strlen(s);
        for (i = j; i < len; i++) {
            if ((s[i] >= '0' && s[i] <= '9') || s[i] == ' ' || s[i] == '/' || s[i] == '-' || s[i] == '+') {
                if (s[i] != ' ' && s[i] != '/' && s[i] != '-') {
                    if (j < n - 1)
                        d[j++] = s[i];
                    else {
                        ret = 0;
                        i = len;
                    }
                }
            } else {
                ret = 0;
                i = len;
            }
        }
        d[j] = 0;
    } else
        ret = 0;
    return ret;
}
