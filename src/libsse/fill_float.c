void fill_float(float *p, int n, float v)
{
    int i;

    for (i = 0; i < n; i++) {
        *p++ = v;
        *p++ = v;
    }
}
