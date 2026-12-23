extern const float g_cos[] __asm__("d_0003d530");

void window_apply(const short *src, float *dst, const int n)
{
    int i, idx, step;
    int shift = 0;
    unsigned size = 512;
    float w;

    while (size > n) {
        size >>= 1;
        shift++;
    }
    step = 1 << shift;
    idx = 0;
    for (i = 0; i < n; i++) {
        if (idx > 255)
            w = g_cos[idx - 256] + 1.0f;
        else
            w = 1.0f - g_cos[idx];
        dst[i] = 0.5f * src[i] * w;
        idx += step;
        if (idx > 512)
            idx -= 512;
    }
}
