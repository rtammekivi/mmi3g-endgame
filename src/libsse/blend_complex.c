extern void copy_complex(float *dst, const float *src, int n);
extern void complex_mul(float *dst, float *a, float *b, int n);

void blend_complex(float *dst, float *src, float *w, int n, int k, int total)
{
    int m = n + k;
    int rest = total - m;

    if (n != 0)
        copy_complex(dst, src, n);
    complex_mul(dst + 2 * n, w, src + 2 * n, k);
    if (rest > 0)
        copy_complex(dst + 2 * m, src + 2 * m, rest);
}
