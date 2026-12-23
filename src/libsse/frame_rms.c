short frame_rms(const short *const samples, const int n)
{
    int i, shift;
    int sum = 0;
    unsigned root, rest, trial;

    for (i = 0; i < n; i++)
        sum += samples[i] * samples[i];
    sum /= n;
    if (sum <= 0)
        return 0;
    root = 0;
    rest = 0;
    for (shift = 30; shift >= 0; shift -= 2) {
        rest = (rest << 2) + ((unsigned)(sum & (3 << shift)) >> shift);
        root <<= 1;
        trial = (root << 1) | 1;
        if (rest >= trial) {
            rest -= trial;
            root++;
        }
    }
    if (root > 0x7fff)
        root = 0x7fff;
    return (short)root;
}
