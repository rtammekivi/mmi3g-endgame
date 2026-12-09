void mag2_sum(float *acc, const float *src, int n)
{
    float s = *acc;
    int i;

    for (i = 0; i < n; i++) {
        float re = src[0];
        float im = src[1];
        s += re * re + im * im;
        src += 2;
    }
    *acc = s;
}
