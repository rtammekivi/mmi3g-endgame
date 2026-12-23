typedef struct {
    float re, im;
} Complex;

extern void copy_complex(Complex *, const Complex *, int);
extern void complex_add(Complex *, const Complex *, const Complex *, int);
extern void complex_scale(Complex *, const Complex *, int, float);
void mix_rows(Complex *dst, Complex *const *src, int cnt, int k, int n)
{
    const int m = cnt;
    int i;
    float inv = 1.0f / (float)m;

    copy_complex(dst + k, src[0] + k, n);
    for (i = 1; i < m; i++)
        complex_add(dst + k, dst + k, src[i] + k, n);
    complex_scale(dst + k, dst + k, n, inv);
}
