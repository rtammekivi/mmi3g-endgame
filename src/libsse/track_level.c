int track_level(unsigned mode, float *a, float *r, short n, float up, float down, float thr, short m, float *q)
{
    int ret = 0;
    int i;
    float scale = 0.0f;
    float s = scale;
    float d;

    for (i = n; i < m; i++)
        s += a[i];
    s = s * 0.25f;
    s = s + (*q - s) * 0.9f;
    d = s - *r;
    if (mode <= 10) {
        if (mode == 0)
            scale = 1.0f;
        else
            scale = 0.5f;
    } else if (d > 1e-15f) {
        if ((s + 1.0f) / (*r + 1.0f) > thr)
            ret = 1;
        scale = down;
    } else if (d < -1e-15f)
        scale = up;
    *r += d * scale;
    *q = s;
    return ret;
}
