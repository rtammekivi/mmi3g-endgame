void max_abs(const float *a, int n, float *out)
{
    float m = *a;
    while (n > 0) {
        float v = *a;
        if (!(v > 0.0f))
            v = -v;
        if (v > m)
            m = v;
        n--;
        a++;
    }
    *out = m;
}
