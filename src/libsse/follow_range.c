void follow_range(unsigned mode, float *x, short lo, short hi, float a, float b, float c, int flag, float *s)
{
    int i;
    float k;
    float e;

    if (mode <= 10) {
        k = mode == 0 ? 1.0f : 0.5f;
        for (i = lo; i <= hi; i++)
            s[i] += (x[i] - s[i]) * k;
    } else {
        for (i = lo; i <= hi; i++) {
            e = x[i] - s[i];
            if (e > 1.0e-15f) {
                if (flag != 0)
                    s[i] = s[i] * a;
                else
                    s[i] = s[i] * b;
            } else if (e < -1.0e-15f)
                s[i] += e * c;
        }
    }
}
