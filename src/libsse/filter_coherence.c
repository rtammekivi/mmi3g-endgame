#include <math.h>
float filter_coherence(const float *x, const float *h, int n)
{
    int nx = x[1];
    int nh = h[1];
    int sx = x[2];
    int sh = h[2];
    int rows = nh / n;
    int step = sx / sh;
    int skip = n * step;
    int k = x[6];
    float a = 0.0f, b, e = 0.0f, acc = 0.0f, g;
    const float *X = x + (int)x[0];
    const float *H = h + (int)h[0];
    int i, j, m, p, q;
    float s, y;

    if (nx < nh || k != (int)h[6])
        return 1.0f;
    if (k > 1) {
        if ((int)x[0] > 8 && (int)x[8] != 0)
            a = x[8] / (float)sqrt(x[1]);
        else {
            for (i = 0; i < sx; i++) {
                s = 0.0f;
                for (j = 0, p = i; j < k; j++, p += sx)
                    s += X[p];
                a += s * s;
            }
            a = sqrt(k * a / x[1]);
        }
    } else
        a = x[7] / (float)sqrt(x[1]);
    b = h[7] / (float)sqrt(h[1]);
    if (k > 1) {
        for (i = 0, m = 0; i < sh; i++, m += step) {
            float t;

            s = 0.0f;
            t = 0.0f;
            p = m;
            q = i;
            for (j = 0; j < k; j++) {
                s += X[p];
                y = H[q];
                t += y * y;
                p += sx;
                q += sh;
            }
            e += t * (s * s);
        }
    } else {
        for (i = 0, m = 0; i < sh; i++, m += step) {
            y = H[i];
            e += y * y * (X[m] * X[m]);
        }
    }
    g = e;
    e = sqrt(e / h[1]);
    for (i = 0, m = 0; i < n; i++, m += step) {
        p = nx - m - 1;
        q = nh - i - 1;
        s = 0.0f;
        for (j = 0; j < rows; j++) {
            int u = p;

            y = 0.0f;
            while (u + sx < nh)
                u += sx;
            while (u > 0) {
                y += X[u];
                u -= sx;
            }
            s += H[q] * y;
            p -= skip;
            q -= n;
        }
        acc += s * s;
    }
    return (float)sqrt(acc / g) * 0.85f * (e / (a * b));
}
