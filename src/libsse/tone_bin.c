extern const float g_sin[] __asm__("d_0003d12c");
extern const float g_cos[] __asm__("d_0003d530");
int tone_bin(const float *in, float *out)
{
    int m, n, size;
    int i, j, step;
    unsigned len;
    const float *p;
    int count = 256;

    m = (int)in[0];
    n = (int)in[1];
    size = (int)in[2];
    if (n != 256 && n != 512 && n != 768)
        return 0x115;
    len = 256;
    j = 1;
    while (len > size) {
        len >>= 1;
        j *= 2;
    }
    step = j;
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    if (n == 512 || n == 768) {
        if (n == 768)
            p = in + m + 256;
        else
            p = in + m;
        for (i = 0, j = 0; i < count; i++) {
            out[0] += *p;
            out[1] += *p * g_cos[j];
            out[2] += *p++ * g_sin[j];
            j += step;
        }
    } else
        p = in + m;
    for (i = count, j = count; i > 0; i--) {
        out[0] += *p;
        out[1] += *p * g_cos[j];
        out[2] += -*p++ * g_sin[j];
        j -= step;
    }
    out[0] *= 0.001953125f;
    out[1] *= 0.001953125f;
    out[2] *= -0.001953125f;
    return 0;
}
