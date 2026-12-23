void clip_shorts(float *a, const int off, int n, int total, const float lim, short *dst)
{
    float *p = a + off;

    total -= n;
    while (n > 0) {
        *dst++ = *p < -lim ? (short)-lim : *p > lim ? (short)lim : (short)*p;
        *p++ = 0.0f;
        n--;
    }
    while (total > 0) {
        *dst++ = *a < -lim ? (short)-lim : *a > lim ? (short)lim : (short)*a;
        *a++ = 0.0f;
        total--;
    }
}
