/* asmtree-cflags: -gcc=2.95 -O1 */
int mm_text_to_int(const void *s, int len, unsigned fcc, int *out) __asm__("FUN_08081de0");

#define FCC(s) ((s)[0] << 24 | (s)[1] << 16 | (s)[2] << 8 | (s)[3])

int mm_text_to_int(const void *s, int len, unsigned fcc, int *out)
{
    int v = 0;
    int sign = 1;
    int err = 0;
    int i;
    int d;

    if (s == 0)
        return 0;
    if (fcc == FCC("TX2T") || fcc == FCC("TXT2") || fcc == FCC("2TXT")) {
        const unsigned short *p = s;

        for (i = 0; i < len / 2; i++) {
            d = p[i] - '0';
            if (d >= 0 && d <= 9)
                v = v * 10 + d;
            else if (p[i] == '-')
                sign = -1;
            else if (p[i] != ' ' && p[i] != 0) {
                err = 22;
                break;
            }
        }
    } else if (fcc == FCC("TX4T") || fcc == FCC("TXT4") || fcc == FCC("4TXT")) {
        const unsigned *p = s;

        for (i = 0; i < len / 4; i++) {
            d = p[i] - '0';
            if (d >= 0 && d <= 9)
                v = v * 10 + d;
            else if (p[i] == '-')
                sign = -1;
            else if (p[i] != ' ' && p[i] != 0) {
                err = 22;
                break;
            }
        }
    } else if (fcc == FCC("TXT1") || fcc == FCC("UTF8") || fcc == FCC("TXT0")) {
        const unsigned char *p = s;

        for (i = 0; i < len; i++) {
            d = p[i] - '0';
            if (d >= 0 && d <= 9)
                v = v * 10 + d;
            else if (p[i] == '-')
                sign = -1;
            else if (p[i] != ' ' && p[i] != 0) {
                err = 22;
                break;
            }
        }
    } else
        err = 22;
    if (err == 0)
        *out = v * sign;
    return err;
}
