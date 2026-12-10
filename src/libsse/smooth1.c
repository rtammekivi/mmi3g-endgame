extern void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int size);

void smooth1(float *dst, float *src, float k, int n)
{
    int i;
    float y;

    if (k == 0.0f) {
        StarRec_PAL_memcpy(dst, src, n * 4);
        return;
    }
    y = src[0];
    for (i = 1; i < n; i++) {
        y += (src[i] - y) * k;
        dst[i] = y;
    }
    for (i = n - 2; i >= 0; i--) {
        y += (dst[i] - y) * k;
        dst[i] = y;
    }
}
