void vec_cmp(int n, const float *a, const float *b, char *out, float k)
{
    int i;

    for (i = 0; i < n; i++)
        out[i] = a[i] > b[i] * k;
}
