extern void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned int size);

void smooth4(float *dst, float *src, float a, float b, float c, float e, int n)
{
    int i;
    float y, d, w1, w2, t;
    float inv = 1.0f / n;
    float *p, *q;

    if (a == 0.0f && c == 0.0f) {
        StarRec_PAL_memcpy(dst, src, n * 4);
        return;
    }
    y = src[0];
    i = 1;
    if (i < n) {
        q = dst + 1;
        p = src + 1;
        do {
            t = i * inv;
            w1 = 1.0f - b * t;
            w1 = w1 * w1;
            w1 = w1 * w1 * a;
            w2 = 1.0f - e * t;
            w2 = w2 * w2;
            w2 = w2 * w2 * c;
            d = *p++ - y;
            w1 = d > 0.0f ? w1 : w2;
            y += w1 * d;
            *q++ = y;
            i++;
        } while (i < n);
    }
    for (i = n - 2; i >= 0; i--) {
        t = i * inv;
        w1 = 1.0f - b * t;
        w1 = w1 * w1;
        w1 = w1 * w1 * a;
        w2 = 1.0f - e * t;
        w2 = w2 * w2;
        w2 = w2 * w2 * c;
        d = dst[i] - y;
        w1 = d > 0.0f ? w1 : w2;
        y += w1 * d;
        dst[i] = y;
    }
}
