void follow_env(float *a, float *b, int n, float up, float down)
{
    int i;
    float x;
    float y;
    float d;

    for (i = 0; i < n; i++) {
        x = a[0];
        if (!(x > 0.0f))
            x = -x;
        y = a[1];
        x = y > 0.0f ? x + y : x - y;
        d = x - *b;
        if (d > 0.0f)
            d *= up;
        else if (d < 1.0e-15f)
            d *= down;
        else
            goto skip;
        *b += d;
skip:
        a += 2;
        b++;
    }
}
