extern void vec_mac2(float *dst, const float *a, const float *b, int n);

void ring_convolve(float *const a, const int len, const int count, const int size, int start, const float *b, float *dst)
{
    const float *p;
    int done, n, rest;

    a[len] = a[0];
    start -= count;
    done = 0;
    if (start < 0)
        start += size;
    do {
        p = a + 1;
        if (start == size)
            start = 0;
        n = len;
        if (n > size - start)
            n = size - start;
        vec_mac2(dst + start, p, b + done, n);
        start += n;
        done += n;
        rest = len - n;
        if (rest > 0) {
            p += n;
            vec_mac2(dst, p, b + done, rest);
            done += rest;
            start = rest;
        }
    } while (done < count);
}
