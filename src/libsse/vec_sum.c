void vec_sum(float *acc, const float *a, int n)
{
    float s = *acc;
    int i;

    for (i = 0; i < n; i++)
        s += *a++;
    *acc = s;
}
