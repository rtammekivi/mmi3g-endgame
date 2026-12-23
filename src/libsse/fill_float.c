void fill_float(float *p, float v, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        *p++ = v;
        *p++ = v;
    }
}
