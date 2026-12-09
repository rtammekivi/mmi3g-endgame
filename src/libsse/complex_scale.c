void complex_scale(float *dst, const float *src, int n, float k)
{
    int i;

    for (i = 0; i < n; i++) {
        dst[2 * i] = src[2 * i] * k;
        dst[2 * i + 1] = src[2 * i + 1] * k;
    }
}
