void vec_mag2_acc(float *dst, const float *src, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        float re = src[0];
        float im = src[1];
        *dst += re * re + im * im;
        dst++;
        src += 2;
    }
}
