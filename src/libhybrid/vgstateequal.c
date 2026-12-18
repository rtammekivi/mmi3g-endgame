static __inline__ int vgiFeq(float a, float b)
{
    return a == b;
}

static __inline__ int vgiFne(float x, float y)
{
    return x != y;
}

static __inline__ int vgiEq3(const float *x, const float *y)
{
    int r = 0;
    if (vgiFeq(x[0], y[0]) && vgiFeq(x[1], y[1]) && vgiFeq(x[2], y[2]))
        r = 1;
    return r;
}

static __inline__ int vgiNe2(const float *x, const float *y)
{
    int r = 0;
    if (!vgiFeq(x[0], y[0]) || !vgiFeq(x[1], y[1]))
        r = 1;
    return r;
}

int vgiStateEqual(char *a, int *b, float *c)
{
    int *s = (int *)(a + 4);
    float *d = (float *)(a + 48);
    float *m, *n;
    int ok, i;
    if (*(int *)(a + 4) == b[0] && s[1] == b[1]) {
        m = (float *)s[2];
        n = (float *)b[2];
        ok = 0;
        if (vgiEq3(m, n) && vgiEq3(m + 3, n + 3) && vgiEq3(m + 6, n + 6))
            ok = 1;
        if (ok && !vgiNe2(d, c) && !vgiNe2(d + 2, c + 2) && ((int *)d)[4] == ((int *)c)[4])
            goto match;
    }
    return 0;
match:
    if (s[1] == 2)
        return 1;
    if (vgiFne(((float *)s)[3], ((float *)b)[3]) || s[4] != b[4] || s[5] != b[5] ||
        vgiFne(((float *)s)[6], ((float *)b)[6]) || s[8] != b[8] ||
        vgiFne(((float *)s)[9], ((float *)b)[9]) || s[10] != b[10])
        return 0;
    for (i = 0; i < s[8]; i++)
        if (vgiFne(((float *)s[7])[i], ((float *)b[7])[i]))
            return 0;
    return 1;
}
