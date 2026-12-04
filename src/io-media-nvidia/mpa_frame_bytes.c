/* asmtree-cflags: -gcc=2.95 -qnx -O2 -fno-function-cse */
/* asmtree-syms: __divdi3_i4=0x08045630 */
extern int mpega_bitrates[16][5] __asm__("d_082a4414");
extern int mpega_samplerates[] __asm__("d_082a4554");

int FUN_0808f780(unsigned char *h)
{
    int col, lsf, mpeg25, sr, si, bi, k;
    register int n __asm__("r1");
    register int p __asm__("r1");
    register int bitrate __asm__("r7");

    col = 3 - ((h[1] & 6) >> 1);
    lsf = (((signed char)h[1] >> 3) ^ 1) & 1;
    mpeg25 = h[0] == 0xff && (h[1] & 0xf0) == 0xe0;
    bi = (h[2] & 0xf0) >> 4;
    if (lsf)
        bitrate = mpega_bitrates[bi][((col + 1) >> 1) + 3];
    else
        bitrate = mpega_bitrates[bi][col];
    {
        int s = (h[2] & 0xc) >> 2;
        si = s;
    }
    { register int k __asm__("r0"); __asm__("" : "=r"(k)); __asm__("" : "+r"(si) : "r"(k)); }
    { register int k __asm__("r2"); __asm__("" : "=r"(k)); __asm__("" : "+r"(si) : "r"(k)); }
    if (lsf) {
        if (mpeg25)
            sr = mpega_samplerates[si] >> 2;
        else
            sr = mpega_samplerates[si] >> 1;
    } else
        sr = mpega_samplerates[si];
    if (col) {
        if (lsf)
            p = 72000 * bitrate;
        else
            p = 144000 * bitrate;
    } else
        p = 12000 * bitrate;
    __asm__("" : "+r"(sr) : "r"(p));
    n = (long long)p / sr;
    if (h[2] & 2)
        n++;
    if (col == 0)
        n <<= 2;
    return n;
}
