/* asmtree-cflags: -gcc=2.95 -O2 */
/* asmtree-syms: __divdi3_i4=0x08045630 */
extern const int mpa_bitrates[16][5] __asm__("d_082a4414");
extern const int mpa_rates[4] __asm__("d_082a4554");

int FUN_0808f6a0(const char *h, int *rate)
{
    char b = h[1];
    int layer = 3 - ((b & 6) >> 1);
    int lsf = ((b >> 3) ^ 1) & 1;
    int idx = (h[2] & 0xf0) >> 4;
    int m25 = 0;
    int br, sr;

    if ((unsigned char)h[0] == 0xff)
        m25 = (b & 0xf0) == 0xe0;
    if (lsf)
        br = mpa_bitrates[idx][((layer + 1) >> 1) + 3];
    else
        br = mpa_bitrates[idx][layer];
    sr = mpa_rates[(h[2] & 12) >> 2];
    if (lsf) {
        if (m25)
            sr >>= 2;
        else
            sr >>= 1;
    }
    if (rate)
        *rate = sr;
    return br;
}


int FUN_0808f780(const char *h)
{
    char b = h[1];
    int layer = 3 - ((b & 6) >> 1);
    int lsf = ((b >> 3) ^ 1) & 1;
    int m25 = 0;
    int idx, br, sr, mult, len;

    if ((unsigned char)h[0] == 0xff)
        m25 = (b & 0xf0) == 0xe0;
    idx = (h[2] & 0xf0) >> 4;
    if (lsf)
        br = mpa_bitrates[idx][((layer + 1) >> 1) + 3];
    else
        br = mpa_bitrates[idx][layer];
    sr = mpa_rates[(h[2] & 12) >> 2];
    if (lsf) {
        if (m25)
            sr >>= 2;
        else
            sr >>= 1;
    }
    if (layer == 0)
        mult = 12000;
    else if (lsf)
        mult = 72000;
    else
        mult = 144000;
    len = (long long)(mult * br) / (long long)sr;
    if (h[2] & 2)
        len++;
    if (layer == 0)
        len <<= 2;
    return len;
}
