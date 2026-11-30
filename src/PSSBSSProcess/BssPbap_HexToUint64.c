/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");

unsigned char BssPbap_HexToUint64(const char *s, void *out) __asm__("FUN_081bd748");

unsigned char BssPbap_HexToUint64(const char *s, void *out)
{
    unsigned char ok = 1;
    int len = StarRec_PAL_strlen(s);
    int bits = 0;
    unsigned char buf[8];
    int i;
    char c;
    int j;

    for (j = 0; j < 8; j++)
        buf[j] = 0;
    for (i = len - 1; i >= 0 && bits < 64; i--) {
        c = s[i];
        if ((unsigned char)(c - '0') <= 9) {
            buf[bits / 8] |= (unsigned char)(c - '0') << (bits % 8);
            bits += 4;
        } else if ((unsigned char)(c - 'A') <= 5) {
            buf[bits / 8] |= (unsigned char)(c - 'A' + 10) << (bits % 8);
            bits += 4;
        } else if ((unsigned char)(c - 'a') <= 5) {
            buf[bits / 8] |= (unsigned char)(c - 'a' + 10) << (bits % 8);
            bits += 4;
        } else
            ok = 0;
    }
    if (bits < 64)
        ok = 0;
    else if (i >= 0)
        ok = 0;
    if (out != 0)
        StarRec_PAL_memcpy(out, buf, 8);
    return ok;
}
