extern void vec_mag2(float *dst, const float *src, int n);

void floor_track(const float *const src, float *const power, float *const floor, const float ratio,
    unsigned char *flags, float *const excess, unsigned short *const count, float *damp, float *const step, const int n,
    const float speed, const unsigned frames)
{
    int i;
    float x, y, z, d;

    vec_mag2(power, src, n);
    x = 0.0f;
    for (i = 3; i < n; i++)
        x += (power[i] + power[i] - floor[i]) / (floor[i] + 1.0f);
    x /= (float)(n - 3);
    if (x < 0.0f)
        x = 0.0f;
    if (*count <= 199) {
        if (x > 10.0f)
            ++*count;
        else
            *count = 0;
    } else if (x > 1.0f)
        x = 1.0f;
    else
        *count = 0;
    y = 1.0f / (x + 0.05f);
    if (0.05f > y)
        y = 0.02f;
    if (frames <= 9)
        y = 1.0f;
    if (frames <= 29)
        z = frames <= 9 ? 0.3f : 0.1f;
    else
        z = 0.01f * y * speed;
    for (i = 0; i < n; i++) {
        d = power[i] - floor[i];
        if (d < -1.0e-15f || d > 1.0e-15f)
            floor[i] += d * z;
        flags[i] = power[i] > floor[i] * ratio;
    }
    *excess = x;
    *damp = y;
    *step = z;
}
