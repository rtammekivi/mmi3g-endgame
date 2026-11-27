/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");

int GPhoneParse_Number(char **p, int *status, char *buf, int max, char sep) __asm__("FUN_08163e90");

int GPhoneParse_Number(char **p, int *status, char *buf, int max, char sep)
{
    int n = 0;
    int ret = 0;

    if (*status != 1)
        return 0;
    if (((unsigned char)(**p - '0') <= 9 | **p == '+') || **p == '*' || **p == '#') {
        while (((unsigned char)(**p - '0') <= 9 | **p == '+') || **p == '*' || **p == '#') {
            buf[n++] = **p;
            if (n >= max) {
                *status = 2;
                n = 0;
                break;
            }
            (*p)++;
        }
        ret = GPhoneParse_Char(p, status, sep);
    } else
        *status = 2;
    buf[n] = 0;
    return ret;
}
