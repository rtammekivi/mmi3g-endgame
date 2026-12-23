extern void vec_mag2(float *dst, const float *src, int n);
#define MIN(a, b) ((a) > (b) ? (b) : (a))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
void band_level(const unsigned frames, const float *const x, float *const power, float *const smooth, const float dt, float *const out, int *cnt, float *lo, float *hi, const int n)
{
    int i, j, k, bands, rest;
    int end;
    float acc, tot, x1, d;
    float mn, mx, t, g;
    const float a = dt * 0.17227f * 0.25f;

    vec_mag2(power, x, n);
    bands = (n - 6) / 8;
    rest = MIN(n, 126) + bands * -8 - 6;
    acc = 0.0f;
    j = 6;
    for (i = 0; i < bands; i++) {
        t = 0.0f;
        g = 1.0e-10f;
        for (k = 0; k < 8; k++, j++) {
            t += power[j];
            g += smooth[j];
        }
        acc += t / g;
    }
    if (rest > 0) {
        t = 0.0f;
        g = 1.0e-10f;
        for (k = 0; k < rest; k++, j++) {
            t += power[j];
            g += smooth[j];
        }
        acc += t / g;
        bands++;
    }
    acc = acc * (2.0f / (float)bands) - 1.0f;
    if (acc < 0.05f)
        acc = 0.05f;
    *out = acc;
    bands = (n - 6) / 15;
    j = 6;
    if (bands > 7)
        bands = 7;
    rest = 111;
    end = n;
    if (n > rest)
        end = 111;
    rest = end + bands * -15 - 6;
    tot = 0.0f;
    for (i = 0; i < bands; i++) {
        mx = mn = power[j];
        for (k = 0; k < 15; k++, j++) {
            if (mn > power[j])
                mn = power[j];
            else if (power[j] > mx)
                mx = power[j];
        }
        lo[i] += (mn - lo[i]) * a;
        hi[i] += (mx - hi[i]) * a;
        tot += hi[i] / (lo[i] + 1.0e-10f);
    }
    if (rest > 0) {
        mx = mn = power[j];
        for (k = 0; k < rest; k++, j++) {
            if (mn > power[j])
                mn = power[j];
            if (power[j] > mx)
                mx = power[j];
        }
        lo[i] += (mn - lo[i]) * a;
        hi[i] += (mx - hi[i]) * a;
        tot += hi[i] / (lo[i] + 1.0e-10f);
        bands++;
    }
    g = 1.0f / acc;
    tot /= (float)bands;
    if (g < 0.001f)
        g = 0.001f;
    if (g < 0.01f)
        (*cnt)++;
    else
        *cnt = 0;
    if (g > 0.35f || frames <= 14) {
        t = 0.02f * g;
        if (t > 1.0f)
            t = 1.0f;
        if (frames == 0)
            t = 1.0f;
        else if (frames <= 14)
            t = 0.1f;
        for (i = 0; i < n; i++) {
            x1 = smooth[i];
            x1 += (power[i] - x1) * t;
            smooth[i] = MAX(x1, 1.0f);
        }
    } else if (*cnt <= 119) {
        const int low = tot < 100.0f;
        const float up = low ? 1.03f : 1.003f;

        for (i = 0; i < n; i++) {
            x1 = smooth[i];
            const float d = power[i] - x1;
            if (low || d > 0.0f)
                x1 *= up;
            else
                x1 += d * 0.02f;
            smooth[i] = MAX(x1, 1.0f);
        }
    } else {
        for (i = 0; i < n; i++) {
            x1 = smooth[i];
            d = power[i] - x1;
            x1 += d * 0.01f;
            smooth[i] = MAX(x1, 1.0f);
        }
    }
}
