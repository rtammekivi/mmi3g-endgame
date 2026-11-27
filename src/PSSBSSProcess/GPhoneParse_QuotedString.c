/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");

int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163b5c");

int GPhoneParse_QuotedString(char **p, int *status, char *buf, int max, char sep)
{
    int n = 0;
    int ret = 0;

    if (*status != 1)
        return 0;
    if (**p == '"') {
        (*p)++;
        while (**p != '"' || (**p == '"' && sep != 0 && (*p)[1] != sep && (*p)[1] != '\n' && (*p)[1] != '\r' && (*p)[1] != 0)) {
            buf[n++] = **p;
            if (**p == 0 || n >= max) {
                if (sep != 0) {
                    while (n > 0 && **p != '"') {
                        n--;
                        (*p)--;
                    }
                    if (n > 0 && **p == '"') {
                        (*p)--;
                        n--;
                    } else {
                        *status = 2;
                        n = 0;
                    }
                } else {
                    *status = 2;
                    n = 0;
                }
                break;
            }
            (*p)++;
        }
        if (*status == 1) {
            (*p)++;
            ret = GPhoneParse_Char(p, status, sep);
        }
    } else
        *status = 2;
    buf[n] = 0;
    return ret;
}
