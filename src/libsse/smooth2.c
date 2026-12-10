extern void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int size);

void smooth2(float *dst, float *src, float up, float down, int n)
{
    int i;
    float y, d, w;

    if (up == 0.0f && down == 0.0f) {
        StarRec_PAL_memcpy(dst, src, n * 4);
        return;
    }
    y = src[0];
    dst[0] = y;
    for (i = 1; i < n; i++) {
        d = src[i] - y;
        w = d > 0.0f ? up : down;
        y += w * d;
        dst[i] = y;
    }
    for (i = n - 2; i >= 0; i--) {
        d = dst[i] - y;
        w = d > 0.0f ? up : down;
        y += w * d;
        dst[i] = y;
    }
}
