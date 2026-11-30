/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
void mc_copy4(void *c, const unsigned *s, unsigned *d, unsigned char n, unsigned stride) __asm__("FUN_08289380");
void mc_copy8(void *c, const unsigned *s, unsigned *d, unsigned char n, unsigned stride) __asm__("FUN_082893e0");

void mc_copy4(void *c, const unsigned *s, unsigned *d, unsigned char n, unsigned stride)
{
    unsigned k = stride >> 2;
    d[0] = s[0];
    d[4] = s[k];
    d[8] = s[2 * k];
    d[12] = s[3 * k];
    if (n > 4) {
        d[16] = s[4 * k];
        d[20] = s[5 * k];
        d[24] = s[6 * k];
        d[28] = s[7 * k];
    }
}

void mc_copy8(void *c, const unsigned *s, unsigned *d, unsigned char n, unsigned stride)
{
    unsigned k = stride >> 2;
    d[0] = s[0];
    d[1] = s[1];
    d[4] = s[k];
    d[5] = s[k + 1];
    d[8] = s[2 * k];
    d[9] = s[2 * k + 1];
    d[12] = s[3 * k];
    d[13] = s[3 * k + 1];
    if (n > 4) {
        d[16] = s[4 * k];
        d[17] = s[4 * k + 1];
        d[20] = s[5 * k];
        d[21] = s[5 * k + 1];
        d[24] = s[6 * k];
        d[25] = s[6 * k + 1];
        d[28] = s[7 * k];
        d[29] = s[7 * k + 1];
        if (n > 8) {
            d[32] = s[8 * k];
            d[33] = s[8 * k + 1];
            d[36] = s[9 * k];
            d[37] = s[9 * k + 1];
            d[40] = s[10 * k];
            d[41] = s[10 * k + 1];
            d[44] = s[11 * k];
            d[45] = s[11 * k + 1];
            d[48] = s[12 * k];
            d[49] = s[12 * k + 1];
            d[52] = s[13 * k];
            d[53] = s[13 * k + 1];
            d[56] = s[14 * k];
            d[57] = s[14 * k + 1];
            d[60] = s[15 * k];
            d[61] = s[15 * k + 1];
        }
    }
}
