void fft(float *const x, int sign, const unsigned n, const float *cosine, const float *sine)
{
    unsigned i, j, m, span, next, idx, step;
    const unsigned half = n >> 1;
    const float s = (float)sign;
    float wr, wi, re, im;

    j = half + 1;
    for (i = 3; i < n; i += 2) {
        if (j > i) {
            re = x[j - 1];
            x[j - 1] = x[i - 1];
            x[i - 1] = re;
            re = x[j];
            x[j] = x[i];
            x[i] = re;
        }
        m = half;
        while (m > 1 && j > m) {
            j -= m;
            m >>= 1;
        }
        j += m;
    }
    step = 256;
    for (span = 2; span < n; span = next) {
        next = span * 2;
        idx = 0;
        for (m = 1; m < span; m += 2) {
            wr = cosine[idx];
            wi = sine[idx] * s;
            for (i = m; i < n; i += next) {
                j = i + span;
                re = wr * x[j - 1] - wi * x[j];
                im = wr * x[j] + wi * x[j - 1];
                x[j - 1] = x[i - 1] - re;
                x[j] = x[i] - im;
                x[i - 1] += re;
                x[i] += im;
            }
            idx += step;
        }
        step >>= 1;
    }
}
