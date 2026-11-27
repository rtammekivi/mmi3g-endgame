extern int wav_alaw_base[] __asm__("d_08224cf0");

short wav_alaw_to_linear(unsigned char a)
{
    unsigned sign;
    unsigned m;
    int t;

    a ^= 0x55;
    sign = a & 0x80;
    m = a & 0x7f;
    t = m;
    if (m > 15) {
        t >>= 4;
        t = wav_alaw_base[t] + ((m & 15) << (t + 3));
    } else
        t = t * 16 + 8;
    if (!sign)
        t = -t;
    return (short)t;
}
