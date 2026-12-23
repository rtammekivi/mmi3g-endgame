typedef struct {
    short from, to;
    int center;
    const float *w;
} Band;

#define LIMIT(x, lo, hi) ((lo) > (x) ? (lo) : (x) > (hi) ? (hi) : (x))

void band_extend(float *a, float *b, const Band *rows, short limit, short gain, int mirror, short k0, short k1, short k2,
    float *out, int *hit)
{
    float *cur;
    short j;
    int i, k;
    int ok;
    float all, top, x, y;

    x = 0.0f;
    all = x;
    top = x;
    cur = a;
    ok = 1;
    for (j = 0; j <= k1 - k0; j++) {
        const Band *r = &rows[j];
        const float *w;
        int to;
        short from;

        x = 0.0f;
        a[j] = 0.0f;
        w = r->w;
        from = r->from;
        to = r->to;
        for (k = from; k <= to; k++) {
            a[j] += w[k] * a[k0 + k];
            x += w[k] * b[k0 + k];
        }
        if (x > 100.0f)
            a[j] = a[j] * b[k0 + j] / x;
        else
            a[j] = 0.0f;
        if (mirror) {
            if (a[j] > a[k0 + j])
                top += a[j];
            else
                top += a[k0 + j];
            all += a[k0 + j];
        }
    }
    if (mirror)
        ok = top > 1.5f * all;
    if (ok) {
        ok = 0;
        for (i = k0; i <= k1; i++) {
            y = a[i];
            if (cur[i - k0] > y) {
                x = (cur[i - k0] + 0.1f) / (y + 0.1f);
                y = LIMIT(x, 1.0f, (float)limit);
                y -= 1.0f;
                out[i] = (float)gain * y * 0.1f;
                ok = 1;
            } else
                out[i] = 0.0f;
        }
        if (mirror) {
            j = 2 * k1 - i + 1;
            for (i = k1 + 1; i <= k2; i++) {
                y = cur[j - k0] * (b[i] + 0.1f) / (b[j] + 0.1f);
                if (y > a[i]) {
                    x = y / (a[i] + 0.1f);
                    y = LIMIT(x, 1.0f, (float)limit);
                    y -= 1.0f;
                    out[i] = (float)gain * y * 0.1f;
                    ok = 1;
                } else
                    out[i] = 0.0f;
            }
        }
    }
    *hit = ok;
}
