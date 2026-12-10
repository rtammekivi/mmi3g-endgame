extern void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int size);

void smooth3(float *dst, float *src, float a, float b, int n)
{
    int i;
    float y, d, w;
    float inv = 1.0f / n;

    if (a == 0.0f) {
        StarRec_PAL_memcpy(dst, src, n * 4);
        return;
    }
    y = src[0];
    for (i = 1; i < n; i++) {
        w = 1.0f - i * b * inv;
        w = w * w;
        w = w * w;
        d = src[i] - y;
        y += w * a * d;
        dst[i] = y;
    }
    for (i = n - 2; i >= 0; i--) {
        w = 1.0f - i * b * inv;
        w = w * w;
        w = w * w;
        d = dst[i] - y;
        y += w * a * d;
        dst[i] = y;
    }
}
