extern void complex_mul(float *dst, float *a, float *b, int n);
extern void copy_complex(float *dst, const float *src, int n);

void mul_rows(int n, float **a, float **b, float **c, int k, int m)
{
    int i;
    int rest = m - k;

    for (i = 0; i < n; i++) {
        complex_mul(c[i], b[i], a[i], k);
        if (rest > 0)
            copy_complex(c[i] + 2 * k, b[i] + 2 * k, rest);
    }
}
