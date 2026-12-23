extern const float g_cos[] __asm__("d_0003d530");

void dft(float *out, int from, int to, const float *samples, int n, int size)
{
    int i, bin;
    int step;
    int half = 256;
    int stride = 0;
    const float scale = 1.0f / (float)n;
    unsigned phase = 512;

    while (phase > size) {
        phase >>= 1;
        stride++;
    }
    step = 1 << stride;
    stride = from * step;
    for (bin = from; bin < to; bin++) {
        out[bin] = 0.0f;
        phase = 0;
        for (i = 0; i < n; i++) {
            if (phase >= half)
                out[bin] += samples[i] * -g_cos[phase - half];
            else
                out[bin] += samples[i] * g_cos[phase];
            phase += stride;
            if (phase > 512)
                phase -= 512;
        }
        stride += step;
        half = 256;
        out[bin] *= scale;
    }
}
