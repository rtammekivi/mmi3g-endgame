void gain_curve(const float *const a, const float *const b, const float *const scale, float *const dst, const int n,
    const int expand)
{
    int i;
    float x, y;

    for (i = 0; i < n; i++) {
        x = a[i] * scale[i];
        y = b[i] + 1.0e-10f;
        if (x > y)
            x = 1.0f;
        else if (y * 0.1f > x)
            x = 0.0f;
        else {
            x = x / y;
            x *= x;
        }
        dst[i] = x;
    }
    if (expand > 0)
        for (i = 0; i < n; i++)
            dst[i] = dst[i] * (dst[i] * 0.1f);
}
