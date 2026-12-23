#include "sse.h"
#include "level_math.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    int (*fn)(int id, int a, int b, int type, void *data, int arg);
    int arg;
    unsigned short id;
} Hook;

typedef struct {
    Hook *hook[4];
} Hooks;

typedef struct {
    float level, floor;
    int valid;
} Entry;

typedef struct {
    int n;
    short f4;
    short settle;
    char p8[4];
    float slope, offset, f20, f24, f28, f32, f36, f40;
    float steepest, f48, f52, f56, f60, f64;
    char p68[12];
    float error;
    short f84, f86;
    short low, high, end, start;
    char p96[2];
    short rise, area;
    char p102[2];
    short peaks;
    char p106[66];
    Entry ring[15];
    short count, pos;
    int f356;
    Hooks *hooks;
} State;

typedef struct {
    char p0[12];
    const float *base;
    char p16[8];
    float *level;
    char p28[38];
    short f66;
    char p68[4];
    short f72;
    char p74[9];
    char f83;
    char p84[2];
    char f86, f87;
} Frame;

typedef struct {
    short active;
    float *gain;
} Out;

static void envelope_ring(short a, short b, char hold, State *s);
static int peak_check(short mid, short left, short right, short rise, short area, const float *v, const State *o)
    __attribute__((pure));
static int find_max(const float *a, short start, short *out, short end, short step);
static int find_min(const float *a, short start, short *out, short end, short step);
static int curve_run(short a, short b, const float *in, const State *p, const Out *q);

#define NOTIFY(k, p) \
    if (s->hooks && s->hooks->hook[k]) \
        s->hooks->hook[k]->fn(s->hooks->hook[k]->id, 0, 1, 6, p, s->hooks->hook[k]->arg)

static __inline__ void fit_line(const Frame *const f, State *const s)
{
    const float *const base = f->base;
    float *const level = f->level;
    short left, right, mid;
    float slope = 0.0f, sxy, sxx, sum, sy, sx, sw, err;
    const short low = s->low;
    const short high = s->high;
    const short rise = s->rise;
    const short area = s->area;
    int i, wide;

    sy = 0.0f;
    sx = 0.0f;
    sw = 0.0f;
    err = 0.0f;
    sxy = 0.0f;
    sxx = 0.0f;
    sum = 0.0f;
    s->peaks = 0;
    mid = low;
    find_min(level, low, &left, MAX(low - 4, 0), -1);
    while (mid < high) {
        find_max(level, left, &mid, high, 1);
        find_min(level, mid, &right, high, 1);
        wide = 1;
        {
            float x = level[mid] - base[mid];

            if (x < 0.0f)
                x = 0.0f;
            if (x > 1000.0f && mid > s->start) {
                wide = !peak_check(mid, left, right, rise, area, level, s);
                if (!wide)
                    s->peaks++;
            }
        }
        for (i = left; i < right; i++) {
            if (wide || i < mid || i > mid + 1) {
                float x;
                const float w = (float)(high - i) * 0.25f + 1.0f;
                const float k = w * i;

                if (base[i] > 4000.0f)
                    x = level[i] - base[i];
                else
                    x = level[i] - 4000.0f;
                if (x < 0.0f)
                    x = 0.0f;
                sxy += x * k;
                sy += x * w;
                sxx += k * i;
                sx += k;
                sw += w;
            }
        }
        left = right;
        mid = right;
    }
    s->slope = -1.0f;
    s->offset = 0.0f;
    if (sw > 60.0f) {
        float d = sxx - sx * sx / sw;

        if (d > 0.0f) {
            sxy -= sy / sw * sx;
            d = sxy / d;
            slope = MAX(d, -255.0f);
            s->offset = (sy - sx * slope) / sw;
            s->slope = slope;
        }
    }
    for (i = low; i < high + 1; i++) {
        const float w = (float)(high - i) * 0.25f + 1.0f;
        float x = level[i] - base[i] - s->slope * i - s->offset;

        x = x > 0.0f ? x : -x;
        err += x * w;
        sum += w;
    }
    if (sum != 0.0f)
        err /= sum;
    else
        err = 0.0f;
    {
        const float x = err - s->error;
        float offset = s->offset;

        if (x > 0.0f)
            offset -= 2.0f * x;
        s->error += s->f36 * x;
        s->offset = offset;
    }
    if (s->offset < 0.0f || s->offset > 7000.0f) {
        s->offset = 0.0f;
        s->slope = -1.0f;
    }
    if (s->slope > s->steepest) {
        s->slope = -1.0f;
        s->offset = 0.0f;
    }
}

static __inline__ int is_peak(short i, const short n, const float *level, const float *base, const State *s)
{
    short left, right;
    int ret = 0;

    if (i > 1 && level[i - 1] > level[i])
        i--;
    if (i < n - 2 && level[i + 1] > level[i])
        i++;
    if (level[i] - base[i] > 800.0f) {
        find_min(level, i, &left, 1, -1);
        find_min(level, i, &right, n - 1, 1);
        ret = peak_check(i, left, right, s->rise, s->area, level, s);
    }
    return ret;
}

static __inline__ void notch(const short mid, const short a, const short b, const float *const in, const State *const s,
    const Out *const o)
{
    const float k = s->f64;
    const float a0 = s->f24;
    float *const out = o->gain;
    float x, g;
    int i;

    if (a0 > 0.0f) {
        x = s->f20 * mid + a0;
        if (!(x > 0.0f))
            x = 0.0f;
    } else
        x = 0.0f;
    if (x > 5000.0f) {
        for (i = a; i <= b; i++)
            out[i] = 0.0f;
    } else if (x < 0.0f) {
        for (i = a; i <= b; i++)
            out[i] = in[i];
    } else {
        x = x * k * 0.02f;
        g = 1.0f;
        if (x != 0.0f) {
            FloatBits u;
            short n;

            u.f = x * 0.1660964f;
            n = (short)u.f;
            if (u.f < 0.0f)
                n = n - 1;
            u.f -= n;
            u.f = (0.34270835f * u.f + 0.6520217f) * u.f + 1.0023915f;
            u.s.hi = (u.s.hi & 0x407f) | ((n + 127) << 7);
            g = u.f;
        }
        for (i = a; i <= b; i++) {
            const float x = 1.0f - (1.0f - in[i]) * g;

            out[i] = x > 0.0f ? x : 0.0f;
        }
    }
}

static __inline__ void curves(const float *const level, const float *const base, const float *hist, const float limit,
    const State *s, Out *const out, const int on)
{
    int i;
    int peak = 0;
    short pos = 0;
    const short n = s->n;
    float *const gain = out->gain;
    int done = 0;

    if (s->f32 < s->f48 || s->f24 < s->f52)
        done = 1;
    else {
        int use = 0;

        out->active = 1;
        if ((on || s->peaks > 4) && s->peaks > 1)
            use = 1;
        if (use) {
            const short end = s->end;
            int step = 1;

            while (!done) {
                done = 1;
                if (pos < end) {
                    short i = pos + 1;
                    short a, b;
                    int found = 0;

                    while (!found && i < end) {
                        if (level[i] > level[i - 1] && level[i] > level[i + 1])
                            found = 1;
                        else
                            i++;
                    }
                    if (found) {
                        a = i - step;
                        a = MAX(a, pos);
                        b = i + 1;
                        b = MIN(b, end);
                        if (!peak)
                            peak = is_peak(i, n, level, base, s);
                    } else {
                        b = end;
                        i = end;
                        a = end;
                    }
                    done = curve_run(pos, a, hist, s, out);
                    if (done)
                        pos = i - step;
                    else {
                        if (!peak || i < s->start)
                            done = curve_run(a, b, hist, s, out);
                        else
                            notch(i, a, b, hist, s, out);
                        pos = b;
                    }
                }
            }
        }
    }
    if (done) {
        if (n - pos > 0)
            StarRec_PAL_memcpy(out->gain + pos, hist + pos, (unsigned short)(n - pos) * 4);
    } else
        curve_run(pos, n, hist, s, out);
    for (i = 0; i < n; i++)
        if (gain[i] > limit)
            gain[i] = 1.0f;
}

int line_gains(const float *hist, const Frame *f, unsigned int count, const float limit, State *s, Out *out)
{
    const int settled = count > s->settle;

    out->active = 0;
    if (!settled || f->f86) {
        s->slope = -1.0f;
        s->offset = 0.0f;
        if (!f->f86)
            envelope_ring(f->f66, f->f72, f->f83, s);
        StarRec_PAL_memcpy(out->gain, hist, s->n * 4);
    } else {
        int on;

        fit_line(f, s);
        envelope_ring(f->f66, f->f72, f->f83, s);
        on = f->f83 && !f->f87;
        curves(f->level, f->base, hist, limit, s, out, on);
    }
    NOTIFY(0, &s->f32);
    NOTIFY(1, &s->f24);
    NOTIFY(2, &s->offset);
    return 0;
}
