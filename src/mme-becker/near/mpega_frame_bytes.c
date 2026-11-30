extern int mpega_bitrates[16][5] __asm__("d_081f6a0c");
extern int mpega_samplerates[] __asm__("d_081f6b4c");

int mpega_frame_bytes(unsigned char *h)
{
    int col, lsf, mpeg25, bitrate, sr, si, bi, n, k;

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
    if (lsf) {
        if (mpeg25)
            sr = mpega_samplerates[si] >> 2;
        else
            sr = mpega_samplerates[si] >> 1;
    } else
        sr = mpega_samplerates[si];
    if (col) {
        if (lsf)
            n = (long long)(72000 * bitrate) / sr;
        else
            n = (long long)(144000 * bitrate) / sr;
    } else
        n = (long long)(12000 * bitrate) / sr;
    if (h[2] & 2)
        n++;
    if (col == 0)
        n <<= 2;
    return n;
}
