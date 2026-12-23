#define MIN(a, b) ((a) > (b) ? (b) : (a))

void follow_min(const float *const x, const float *const y, float *const dst, const int mode, const int n, const float up,
    const float down)
{
    int i;
    float a, b;

    if (mode <= 9) {
        for (i = 0; i < n; i++) {
            float t;

            a = x[i];
            b = y[i];
            t = MIN(a, b);
            dst[i] += (t - dst[i]) * down;
        }
    } else {
        for (i = 0; i < n; i++) {
            float t, c, d;

            a = x[i];
            b = y[i];
            t = MIN(a, b);
            c = dst[i];
            d = t - c;
            if (d > 0.0f)
                dst[i] = c * up;
            else
                dst[i] = c + d * down;
        }
    }
}
