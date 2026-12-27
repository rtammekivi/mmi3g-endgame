#include "sse.h"

typedef struct {
    int (*fn)(unsigned short id, int channel, int n, int size, const void *data, void *user);
    void *user;
    unsigned short id;
} Tap;

typedef struct {
    Tap *f0;
    Tap *weights;
    Tap *output;
    Tap *gate;
    Tap *flags;
    Tap *echo;
    Tap *gains;
} Taps;

typedef struct {
    unsigned int n;
    int total;
    unsigned int settle;
    int fc;
    int f10;
    int f14;
    int f18;
    int shape;
    float rise;
    float fall;
    float up;
    float down;
    float gate_base;
    float gate_slope;
    float gate_low;
    float decay;
    float alpha_max;
    float alpha_on;
    int lo;
    int hi;
    float floor;
    float over_base;
    float over_slope;
    float over_low;
    float over_step;
    unsigned int bins;
    float gain_floor;
    float fill;
    float f70;
    int by_state;
    float f78;
    float f7c;
    float f80;
    float width;
    float f88;
    float f8c;
    float f90;
    float hang_scale;
    float hang_level;
    int boost;
} PostConfig;

typedef struct {
    short active;
    float *weights;
} Detection;

typedef struct {
    PostConfig cfg;
    float *hist;
    float **rows;
    float *weights;
    float *gains;
    float *smooth;
    float *work;
    unsigned int seed;
    int row;
    unsigned int count;
    int pos;
    int start;
    float alpha;
    char dither;
    Detection *detection;
    void *detector;
    Taps *taps;
    char *flags;
} PostFilter;

typedef struct {
    void *f0;
    float *ref;
    float *noise;
    float *fc;
    float *smoothed;
    float *power;
    float *f18;
    float *echo;
    char pad20[0x30 - 0x20];
    float ratio;
    float state;
    char pad38[0x40 - 0x38];
    short hang;
    char pad42[0x4c - 0x42];
    float speed;
    char pad50[0x57 - 0x50];
    char echo_on;
    char pad58;
    char loud;
    char off;
} PostFrame;

extern void vec_sum(float *out, const float *a, int n);
extern void fill_one(float *p, float v, int n);
extern void fill_float(Complex *p, float v, int n);
extern int line_gains(const float *hist, const PostFrame *f, unsigned int count, const float limit, void *s,
    Detection *out);

#define CLAMP(x, a, b) ((x) < (a) ? (a) : (x) > (b) ? (b) : (x))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

static __inline__ void wiener(const PostConfig c, const Complex *spec, const float *power, const float *noise, int row,
    int ramp, float gate, unsigned int count, float over, float *hist, float **rows, float *alpha, float *work)
{
    const float *e;
    unsigned int i;
    const int prev = row == 0 ? 1 : row - 1;
    const unsigned int settle = c.settle;
    const unsigned int bins = c.bins;
    float lim = c.floor;
    const float *before = rows[prev];
    float *after = rows[row];
    float least = over;

    if (!ramp)
        lim = 1.0f;
    if (spec != 0) {
        float *dst = work;

        StarRec_PAL_memcpy(dst, power, c.n * sizeof(float));
        if (count > settle) {
            const int hi = c.hi;
            const int lo = c.lo;
            float num = 0.0f;
            float den = 1e-10f;
            float r;

            *alpha *= c.decay;
            vec_sum(&num, dst + lo, hi - lo);
            vec_sum(&den, noise + lo, hi - lo);
            r = num / den;
            if (r > c.alpha_max)
                r = c.alpha_max;
            if (r > *alpha)
                *alpha = r;
        } else
            *alpha = 1.0f;
        if (*alpha < c.alpha_on) {
            for (i = 1; i < c.n; i++) {
                const float re = spec[i].re;
                const float im = spec[i].im;
                const float m = re * re + im * im;

                if (m > dst[i])
                    dst[i] = m;
            }
        }
        e = dst;
    } else
        e = power;
    for (i = 0; i <= bins; i++) {
        float g = MAX(before[i], least);

        g = 1.0f - noise[i] / ((e[i] + 1e-10f) * g);
        if (g > lim)
            g = 1.0f;
        else if (count < settle || gate > g)
            g = gate;
        after[i] = g;
        hist[i] = MIN(g, before[i]);
    }
    for (; i < c.n; i++) {
        float g;

        least += c.over_step;
        g = MAX(before[i], least);
        g = 1.0f - noise[i] / ((e[i] + 1e-10f) * g);
        if (g > lim)
            g = 1.0f;
        else if (count < settle || gate > g)
            g = gate;
        after[i] = g;
        hist[i] = MIN(g, before[i]);
    }
}

static __inline__ float ramp_unit(float x, const float offset, const float slope)
{
    x = (x + offset) * slope;
    x = CLAMP(x, -1.0f, 1.0f);
    return x * 0.5f + 0.5f;
}

static __inline__ void suppress(const PostConfig c, const float *power, const float *ref, const float *echo,
    float ratio, float state, short hang, char loud, char on, float *weights, float *gains, float *smooth, float *level)
{
    const int n = c.n;
    int i;

    if (on == 0) {
        fill_one(weights, 1.0f, n);
        fill_one(gains, 1.0f, n);
        *level = 0.0f;
    } else {
        const float cap = c.hang_level;
        const float a = 0.8f * c.width * 0.01f;
        const float b = 0.5f * c.width * 0.01f;
        float *raw = smooth;
        const float a1 = 1.0f - a;
        const float b1 = 1.0f - b;
        const int held = hang > 0;
        float scale = 1.0f;
        float s = 5.0f;
        float t, u;

        if (loud || c.boost)
            scale *= 100.0f;
        if (held)
            scale *= c.hang_scale;
        if (c.by_state)
            s = CLAMP(state, 0.0f, 5.0f);
        for (i = 0; i < n; i++)
            gains[i] = MAX(weights[i], 0.25f);
        t = ramp_unit(ratio * ratio, -0.5f, 2.0f);
        t *= c.f7c;
        u = ramp_unit(s, -2.0f, -0.8f);
        u = u * (c.f80 - 0.5f) + 0.5f;
        scale *= c.f78 * t * u;
        for (i = 0; i < n; i++) {
            float v = echo[i];
            float g;

            if (held && v > ref[i])
                v = cap;
            {
                const float p = power[i];

                g = gains[i];
                g = 1.0f - v * v / (p * g + 1e-10f) * scale;
            }
            if (g < 0.001f)
                g = 0.001f;
            else if (g > 0.7f)
                g = 1.0f;
            raw[i] = g;
        }
        {
            float *p = raw;

            weights[0] = raw[0];
            weights[n - 1] = raw[n - 1];
            for (i = 1; i < n - 1; i++) {
                float m = a1 * p[1] + a * MIN(p[0], p[2]);

                weights[i] = m;
                gains[i] = b1 * m + b * MIN(m, gains[i]);
                p++;
            }
        }
        gains[0] = gains[1];
        gains[n - 1] = gains[n - 2];
        *level = scale;
    }
}

static __inline__ void shape(const PostConfig c, const float *ref, unsigned int count, float *smooth, float *weights,
    int *ppos)
{
    int pos = *ppos;
    unsigned int i;
    float a, a1;

    smooth[0] = ref[0] * 0.5f;
    smooth[1] = ref[1] * 0.5f;
    a = c.rise;
    a1 = 1.0f - a;
    for (i = 2; i < c.n; i++)
        smooth[i] = smooth[i - 1] * a1 + ref[i] * a;
    a = c.fall;
    a1 = 1.0f - a;
    for (i = c.n - 2; i > 0; i--)
        smooth[i] = a1 * smooth[i + 1] + a * smooth[i];
    if (count > c.settle) {
        const int n = c.n;
        const float up = c.up;
        const float down = c.down;
        const float up1 = 1.0f - up;
        const float down1 = 1.0f - down;

        weights[0] = 1.0f;
        for (i = 0; i <= 19; i++) {
            float q, w;

            pos++;
            if (pos >= n)
                pos = 1;
            q = smooth[pos] / (ref[pos] + 1e-10f);
            if (q > 3.0f)
                q = 3.0f;
            w = weights[pos];
            if (q > w)
                w = w * up1 + q * up;
            else
                w = w * down1 + q * down;
            weights[pos] = MAX(w, 1.0f);
        }
        *ppos = pos;
    } else {
        const int n = c.n;

        for (i = 0; i <= 19; i++) {
            pos++;
            if (pos >= n)
                pos = 0;
            weights[pos] = 1.0f;
        }
        *ppos = pos;
    }
}

static __inline__ float uniform(PostFilter *o)
{
    o->seed = o->seed * 0x7ff8a3ed + 0x2aa01d31;
    return (float)(double)o->seed * 4.656612873077393e-10f - 1.0f;
}

int postfilter(const Complex *spec, const Complex *in, int once, int tonal, int noise, PostFrame *f, PostFilter *o,
    Complex **out)
{
    float level;
    float gate;
    float over;
    int both;
    int active;
    int n;
    int start;
    int end;
    int i;
    float *g;

    level = 1.0f;
    gate = 1.0f;
    over = 1.0f;
    both = (noise != 0) & (tonal != 0);
    active = 0;
    start = o->start;
    n = o->cfg.n;
    if (tonal) {
        const float s = f->speed * 0.01f;

        gate = o->cfg.gate_base + o->cfg.gate_slope * (s - 25.0f);
        gate = CLAMP(gate, o->cfg.gate_low, 1.0f);
        over = o->cfg.over_base + o->cfg.over_slope * (s - 25.0f);
        over = CLAMP(over, o->cfg.over_low, 1.0f);
    }
    if (tonal && !f->off)
        wiener(o->cfg, spec, f->power, f->noise, o->row, once == 0, gate, o->count, over, o->hist,
            o->rows, &o->alpha, o->work);
    if (o->detector != 0) {
        line_gains(o->hist, f, o->count, o->cfg.floor, o->detector, o->detection);
        active = o->detection->active & once;
    }
    if (noise && !f->off)
        suppress(o->cfg, f->power, f->ref, f->echo, f->ratio, f->state, f->hang, f->loud, f->echo_on, o->gains,
            o->smooth, o->work, &level);
    if (o->cfg.shape != 0)
        shape(o->cfg, f->ref, o->count, o->work, o->weights, &o->pos);
    end = o->cfg.total - start;
    if (end > n)
        end = n;
    g = o->work;
    if (active) {
        for (i = start; i < end; i++)
            g[i] = o->smooth[i] * o->detection->weights[i];
    } else {
        const float low = o->cfg.gain_floor;

        for (i = start; i < end; i++) {
            const float v = o->smooth[i] * o->hist[i];

            g[i] = MAX(v, low);
        }
    }
    if (o->cfg.shape != 0) {
        for (i = start; i < end; i++)
            g[i] *= o->weights[i];
    }
    for (i = start; i < end; i++) {
        (*out)[i].re = in[i].re * g[i];
        (*out)[i].im = in[i].im * g[i];
    }
    if ((noise | active) != 0 || o->dither) {
        const float fill = o->cfg.fill * gate;
        const float twice = gate + gate;
        float limit = gate;

        if (active || o->dither) {
            both = 1;
            limit = fill;
        }
        for (i = start; i < end; i++) {
            const float v = g[i];
            _Bool hit = 0;

            if (noise) {
                const float x = o->smooth[i];

                if (x < 0.01f)
                    hit = 1;
                else if (x < 0.1f && f->smoothed[i] * x < f->ref[i] * twice)
                    hit = 1;
            }
            if ((both != 0) & !hit && v < limit && f->smoothed[i] * v < f->ref[i] * limit)
                hit = 1;
            if (hit) {
                const float amp = f->ref[i] * o->weights[i] * fill;
                float x = amp * (uniform(o) + uniform(o));

                (*out)[i].re = x;
                x = amp * (uniform(o) + uniform(o));
                (*out)[i].im = x;
            }
            o->flags[i] = hit;
        }
    } else if (o->taps != 0 && o->taps->flags != 0)
        StarRec_PAL_memset(o->flags, 0, n);
    fill_float(*out, 0.0f, start);
    fill_float(*out + end, 0.0f, o->cfg.total - end);
    if (o->taps != 0 && o->taps->output != 0)
        o->taps->output->fn(o->taps->output->id, 0, o->cfg.total, 9, *out, o->taps->output->user);
    if (o->gains != 0 && o->taps != 0 && o->taps->weights != 0)
        o->taps->weights->fn(o->taps->weights->id, 0, n, 6, o->gains, o->taps->weights->user);
    if (o->taps != 0 && o->taps->gains != 0)
        o->taps->gains->fn(o->taps->gains->id, 0, n, 6, o->smooth, o->taps->gains->user);
    if (o->taps != 0 && o->taps->gate != 0)
        o->taps->gate->fn(o->taps->gate->id, 0, 1, 6, &gate, o->taps->gate->user);
    if (o->taps != 0 && o->taps->flags != 0)
        o->taps->flags->fn(o->taps->flags->id, 0, n, 1, o->flags, o->taps->flags->user);
    if (o->taps != 0 && o->taps->echo != 0)
        o->taps->echo->fn(o->taps->echo->id, 0, 1, 6, &level, o->taps->echo->user);
    if (o->count <= 0x7cff)
        o->count++;
    if (++o->row == 2)
        o->row = 0;
    return 0;
}
