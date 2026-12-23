typedef struct {
    float *buf;
    float acc;
    int pos, size, hold, cnt;
    float rise, gain;
    int limit;
} S;

int limit_ring(float *const p, const int n, int c, const int count, const float g, float *out, S *const s)
{
    int i, d, m;
    float *buf;
    float acc, cur, x, y;

    d = c + s->size - 1;
    acc = s->acc;
    buf = s->buf;
    m = s->pos;
    cur = buf[m];
    y = 1.0f;
    if (d >= n)
        d -= n;
    for (i = 0; i < count; i++) {
        x = p[d];
        if (!(x > 0.0f))
            x = -x;
        if (x > g) {
            x = g / x;
            s->cnt = s->hold;
            if (cur > x)
                cur = x;
        } else if ((s->cnt -= 1) <= 0) {
            cur += s->rise;
            cur = 1.0f > cur ? cur : 1.0f;
        }
        acc -= buf[m];
        acc += cur;
        y = s->gain * acc;
        buf[m] = cur;
        p[c] *= y;
        if (++d == n)
            d = 0;
        c++;
        if (c == n)
            c = 0;
        m++;
        if (m == s->size)
            m = 0;
    }
    if (-s->cnt > s->limit) {
        s->cnt = 0;
        acc = (float)s->size;
    }
    s->acc = acc;
    s->pos = m;
    *out = y;
    return 0;
}
