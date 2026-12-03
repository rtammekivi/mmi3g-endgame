/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int SmsPdu_Pack7bit(const unsigned char *src, unsigned int len, unsigned char *dst, unsigned int max)
    __asm__("FUN_0815a908");

int SmsPdu_Pack7bit(const unsigned char *src, unsigned int len, unsigned char *dst, unsigned int max)
{
    unsigned int i;
    unsigned int n = 0;
    unsigned int acc = 0;
    int bits = 0;
    register int rc __asm__("r4") = 0;
    unsigned int c;
    unsigned char b;

    for (i = rc; i < len; i++) {
        __asm__ volatile ("" : : "r" (bits));
        c = src[i];
        if (c == 0x80)
            c = 0;
        acc |= c << bits;
        if (bits != 0) {
            b = acc;
            if (n < max) {
                *dst++ = b;
                n++;
                acc >>= 8;
                bits--;
            } else {
                rc = -2;
                break;
            }
        } else
            bits = 7;
        if (i == len - 1 && bits != 0) {
            b = acc;
            if (n < max)
                *dst = b;
            else
                rc = -2;
        }
    }
    return rc;
}
