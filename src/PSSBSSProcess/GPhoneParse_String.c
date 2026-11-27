/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");

int GPhoneParse_String(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163f38");

int GPhoneParse_String(char **p, int *status, char *buf, int max, char sep)
{
    int n = 0;
    int ret;

    if (*status != 1)
        return 0;
    while (**p != 0 && **p != sep) {
        buf[n++] = **p;
        if (n >= max) {
            *status = 2;
            n = 0;
            break;
        }
        (*p)++;
    }
    ret = GPhoneParse_Char(p, status, sep);
    buf[n] = 0;
    return ret;
}
