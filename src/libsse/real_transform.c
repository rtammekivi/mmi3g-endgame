extern const float g_sin[] __asm__("d_0003d12c");
extern const float g_cos[] __asm__("d_0003d530");
void real_transform(float *const x, const int sign, const unsigned n)
{
    unsigned i, idx, step, len, half;
    float s;
    float a, b, c, d;
    float wr, wi, h, k, t1, t2;

    s = sign == -1 ? 1.0f : -1.0f;
    half = n >> 1;
    len = 512;
    idx = 1;
    while (len > n) {
        len >>= 1;
        idx *= 2;
    }
    step = idx;
    x[half + 1] = -x[half + 1];
    if (sign == -1) {
        x[n] = x[0] - x[1];
        x[0] = x[0] + x[1];
        x[1] = x[n + 1] = 0.0f;
    } else {
        x[1] = (x[0] - x[n]) * 0.5f;
        x[0] = (x[0] + x[n]) * 0.5f;
    }
    for (i = 2; i < half; i += 2, idx += step) {
        a = x[i];
        c = x[n - i];
        b = x[i + 1];
        d = x[n - i + 1];
        wi = g_cos[idx] * s;
        wr = g_sin[idx];
        h = a - c;
        k = b + d;
        t1 = wr * h - wi * k;
        t2 = wi * h + wr * k;
        k = b - d;
        h = a + c;
        x[i] = (h - t1) * 0.5f;
        x[i + 1] = (k - t2) * 0.5f;
        x[n - i] = (h + t1) * 0.5f;
        x[n - i + 1] = (k + t2) * -0.5f;
    }
}
