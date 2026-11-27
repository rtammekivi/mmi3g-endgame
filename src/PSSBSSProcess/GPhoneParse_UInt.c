/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GPhoneParse_Char(char **p, int *status, char c) __asm__("FUN_081639ac");

int GPhoneParse_UInt(char **p, int *status, int *out, char c) __asm__("FUN_08163a84");

int GPhoneParse_UInt(char **p, int *status, int *out, char c)
{
    if (*status != 1)
        return 0;
    if ((unsigned char)(**p - '0') > 9) {
        *status = 2;
        return 0;
    }
    *out = 0;
    while ((unsigned char)(**p - '0') <= 9) {
        *out *= 10;
        *out = *out + *(*p)++ - '0';
    }
    return GPhoneParse_Char(p, status, c);
}
