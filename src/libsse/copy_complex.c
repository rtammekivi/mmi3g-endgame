void copy_complex(float *dst, const float *src, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        dst[2 * i] = src[2 * i];
        dst[2 * i + 1] = src[2 * i + 1];
    }
}
