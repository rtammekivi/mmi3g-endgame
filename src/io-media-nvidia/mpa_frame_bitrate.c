/* asmtree-cflags: -gcc=2.95 -qnx -O2 -fno-function-cse */
extern int mpega_bitrates[16][5] __asm__("d_082a4414");
extern int mpega_samplerates[] __asm__("d_082a4554");

int FUN_0808f6a0(unsigned char *h, int *rate)
{
    int col, lsf, mpeg25, sr, si, bi;
    register int bitrate __asm__("r2");

    col = 3 - ((h[1] & 6) >> 1);
    lsf = (((signed char)h[1] >> 3) ^ 1) & 1;
    bi = (h[2] & 0xf0) >> 4;
    mpeg25 = h[0] == 0xff && (h[1] & 0xf0) == 0xe0;
    if (lsf)
        bitrate = mpega_bitrates[bi][((col + 1) >> 1) + 3];
    else
        bitrate = mpega_bitrates[bi][col];
    {
        int s = (h[2] & 0xc) >> 2;
        si = s;
    }
    { register int k __asm__("r0"); __asm__("" : "=r"(k)); __asm__("" : "+r"(si) : "r"(k)); }
    if (lsf) {
        if (mpeg25)
            sr = mpega_samplerates[si] >> 2;
        else
            sr = mpega_samplerates[si] >> 1;
    } else
        sr = mpega_samplerates[si];
    if (rate)
        *rate = sr;
    return bitrate;
}
