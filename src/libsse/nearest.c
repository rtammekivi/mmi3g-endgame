void nearest(float *a, float v, float *o1, float *o2)
{
    float best = 3.4028235e+38f, d, t, *p;
    int idx = -1, i = 0;

    p = a;
    for (; i <= 6; i++) {
        d = *p - v;
        p += 3;
        if (!(d > 0.0f))
            d = -d;
        if (best > d) {
            best = d;
            idx = i;
        }
    }
    if (idx < 0) {
        t = 0.0f;
        *o1 = t;
    } else {
        t = a[idx * 3];
        *o1 = t;
        t = a[idx * 3 + 1];
    }
    *o2 = t;
}
