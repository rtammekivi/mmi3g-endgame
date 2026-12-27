#include "sse.h"

typedef struct {
    short pos;
    float freq;
    float level;
} Peak;

typedef struct {
    float freq;
    float level;
    short pos;
} Pitch;

typedef struct {
    int (*fn)(unsigned short id, int a, int b, int size, void *data, void *user);
    void *user;
    unsigned short id;
} Tap;

typedef struct {
    Peak peaks[7];
    Pitch hist[3][7];
    float track[3];
    char pad348[356 - 348];
    int rate;
    char pad360[368 - 360];
    int f368;
    int n;
    void *cosine;
    float pitch;
    float mean;
    float dev;
    float last;
    short step;
    short age;
    short first;
    short f402;
    short count;
    short size;
    short f408;
    short found;
    short level;
    short average;
    float *f416;
    void *f420;
    void *f424;
    void *f428;
    char pad432[444 - 432];
    void *f444;
    int voiced;
    int restart;
    int valid;
    short low;
    char pad462[472 - 462];
    short high;
    char pad474[484 - 474];
    float gain;
    float loss;
    float width;
    float delta;
    char pad500[508 - 500];
    float c2;
    float c1;
    float c0;
    float drop;
    int hold;
    short high0;
    short low0;
    short time;
    float *work;
    Tap **taps;
} PitchState;

typedef struct {
    int f0;
    int f4;
    int f8;
    short fc;
    short fe;
    short f10;
    int f14;
    int f18;
} PitchOut;

typedef struct {
    Complex *f0;
    float *f4;
    char pad8[76 - 8];
    float f4c;
    char f50[2];
    char f52;
    char f53[2];
    char f55;
    char f56;
} SseFrame;

extern const float g_reciprocal[] __asm__("d_0003cf78") __attribute__((visibility("hidden")));

void adapt_params(PitchState *o, float s);
void spectral_overlap(Complex *spec, int a, int n, float *out, void *b, void *c, void *d, void *e);
void fill_one(float *p, float v, int n);
void cosine_post(float *x, int n, void *t);
void nearest(Pitch *a, float v, float *o1, float *o2);
void *memcpy(void *, const void *, unsigned int) __asm__("StarRec_PAL_memcpy");
void *memmove(void *, const void *, unsigned int) __asm__("StarRec_PAL_memmove");
void *memset(void *, int, unsigned int) __asm__("StarRec_PAL_memset");

#define ABS(x) ((x) > 0.0f ? (x) : -(x))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

static inline void reduce_noise(const PitchState *o, const float *power, const float *spec, int n, float *a, float *b, short *use, float *out, int half)
{
    const float *scale = g_reciprocal;
    float x, g, m, prev;
    int i, j, k;

    for (i = 0; i < n; i++)
        a[i] = ABS(o->f416[2 * i]) + ABS(o->f416[2 * i + 1]);
    x = 0.0f;
    for (i = 0; i < 7; i++)
        x += a[i];
    k = 7;
    for (i = 0; i < 8; i++) {
        x += a[k];
        b[i] = x / (k + 1);
        k++;
    }
    j = 0;
    for (; i < n - 7; i++) {
        x += a[k];
        x -= a[j];
        j++;
        k++;
        b[i] = x * (1.0f / 15.0f);
    }
    for (; i < n; i++) {
        x -= a[j];
        b[i] = x / (n - j + 2);
        j++;
    }
    for (i = 0; i < n; i++)
        use[i] = a[i] <= b[i];
    x = 0.0f;
    for (i = 0; i < 10; i++) {
        x += use[i] * a[i];
        scale += use[i];
    }
    k = 10;
    for (i = 0; i < 11; i++) {
        x += use[k] * a[k];
        scale += use[k];
        k++;
        b[i] = *scale * x;
    }
    j = 0;
    for (; i < n - 10; i++, j++, k++) {
        x += use[k] * a[k];
        x -= use[j] * a[j];
        scale += use[k];
        scale -= use[j];
        b[i] = *scale * x;
    }
    for (; i < n; i++) {
        x -= use[j] * a[j];
        scale -= use[j];
        j++;
        b[i] = *scale * x;
    }
    x = (ABS(spec[0]) + ABS(spec[1])) / (power[0] + 1.0e-10f) - 1.0f;
    if (x > 0.0f && x < 1.3f) {
        g = x * (1.0f / 1.3f);
        g *= g;
        g *= g;
        out[0] = g * a[0] + (1.0f - g) * b[0];
    } else if (x < 0.0f) {
        g = 0.0f;
        out[0] = b[0];
    } else {
        g = 1.0f;
        out[0] = a[0];
    }
    prev = g;
    k = 1;
    for (i = 1; i < half; i++) {
        x = (ABS(spec[2 * i]) + ABS(spec[2 * i + 1])) / (power[i] + 1.0e-10f) - 1.0f;
        if (x > 0.0f && x < 1.3f) {
            g = x * (1.0f / 1.3f);
            g *= g;
        } else if (x < 0.0f)
            g = 0.0f;
        else
            g = 1.0f;
        m = (g + prev) * 0.5f;
        out[k] = m * a[k] + (1.0f - m) * b[k];
        k++;
        out[k] = g * a[k] + (1.0f - g) * b[k];
        prev = g;
        k++;
    }
    out[n - 1] = b[n - 1];
}

static inline void correlate(const float *spec, const SseFrame *f, PitchState *o, float *w)
{
    float *b = w + o->size + 2;
    const int n = o->n;
    float scale = 1.0f;
    int i;

    reduce_noise(o, f->f4, spec, n, w, b, (short *)(b + n), w, (unsigned short)n >> 1);
    if (n < o->size)
        fill_one(w + n, w[n - 1], o->size - n);
    cosine_post(w, o->size, o->cosine);
    if (w[0] > 0.0f)
        scale = 32767.0f / w[0];
    for (i = 0; i < o->count; i++)
        w[i] = w[i + o->first] * scale;
}

static inline void find_peaks(PitchState *o, const float *w, float delta)
{
    Peak *peaks;
    float max, fall, rise;
    int at, last, up, pos, i, k;

    peaks = o->peaks;
    max = -32768.0f;
    last = 0;
    pos = 0;
    fall = 0.0f;
    rise = 0.0f;
    memset(peaks, 0, sizeof(o->peaks));
    for (i = 0; i <= 6; i++) {
        peaks[i].level = -32768.0f;
        peaks[i].freq = 0.0f;
    }
    o->found = 0;
    up = w[5] > w[4];
    for (i = 5; i < o->count - 1; i++) {
        if (up) {
            int hit = 1;

            if (w[i] > max) {
                max = w[i];
                pos = i;
            }
            if (w[i + 1] + delta > w[i]) {
                if (max > w[i])
                    fall += w[i] - w[i + 1];
                else
                    fall = 0.0f;
                if (delta > fall)
                    hit = 0;
            }
            if (hit) {
                int good = 1;

                fall = 0.0f;
                at = pos;
                if (at - last <= 5) {
                    for (k = 0; k <= 6; k++) {
                        if (peaks[k].pos == last && peaks[k].level > w[at])
                            good = 0;
                    }
                }
                if (good) {
                    for (k = 0; k <= 6; k++) {
                        if (w[at] > peaks[k].level) {
                            memmove(&peaks[k + 1], &peaks[k], (6 - k) * sizeof(Peak));
                            peaks[k].level = w[at];
                            peaks[k].pos = at;
                            last = at;
                            if (o->found <= 6)
                                o->found++;
                            k = 7;
                        }
                    }
                }
                if (++i < o->count - 1) {
                    max = w[i];
                    up = w[i + 1] > max;
                }
            }
        } else {
            if (w[i + 1] > w[i] + delta) {
                up = 1;
                max = w[i];
                rise = 0.0f;
            } else if (w[i + 1] > w[i]) {
                rise += w[i + 1] - w[i];
                if (rise > delta) {
                    rise = 0.0f;
                    up = 1;
                    max = w[i];
                }
            }
        }
    }
    if (o->found == 0) {
        o->level = 0;
        o->pitch = 0.0f;
    } else {
        const float rate = o->rate;

        for (i = 0; i < o->found; i++) {
            const int pos = peaks[i].pos;
            const float a = w[pos - 1], b = w[pos], c = w[pos + 1];
            const float den = b * 2.0f - a - c;
            float x = pos;

            if (den != 0.0f)
                x -= (a - c) / (den * 2.0f);
            peaks[i].freq = rate / (o->first + x);
        }
    }
}

static inline void merge_harmonics(PitchState *o, Pitch *h)
{
    const int n = o->found;
    int i, k, hits;
    short pos, end = o->f402 + o->f408 - 10;
    float norm = 1.0f;

    for (i = 0; i < n; i++) {
        if (h[i].level > 0.0f) {
            int parts;
            float sum;
            short q;

            pos = h[i].pos;
            hits = 0;
            q = pos * 2;
            parts = end / pos - 1;
            if (parts > 0)
                norm = 1.0f / parts;
            sum = 0.0f;

            for (; q < end; q += pos) {
                int found = 0;
                const float tol = q * o->width;

                for (k = 0; k < n; k++) {
                    if (k != i) {
                        const float d = h[k].pos - q;

                        if (!(ABS(d) > tol)) {
                            sum += h[i].level * o->gain * norm;
                            found = 1;
                            h[k].level -= h[i].level * o->loss;
                            hits++;
                            k = n;
                        }
                    }
                }
                if (!found && hits <= 6)
                    sum -= h[i].level * 1.8f * o->gain * norm;
            }
            if (hits)
                sum *= hits * norm;
            sum += h[i].level;
            h[i].level = MIN(sum, 32767.0f);
        }
    }
}

static inline void track_harmonics(PitchState *o)
{
    Pitch *h = o->hist[0];
    int i, j;

    for (i = 0; i <= 6; i++) {
        h[i].freq = o->peaks[i].freq;
        h[i].level = o->peaks[i].level;
        h[i].pos = o->peaks[i].pos + o->first;
    }
    merge_harmonics(o, h);
    o->pitch = 0.0f;
    o->level = -32768;
    for (i = 0; i <= 5; i++) {
        const float x = o->hist[0][i].level;

        for (j = i + 1; j > 0 && h[j].level > h[j - 1].level; j--) {
            Pitch t = h[j];

            h[j] = h[j - 1];
            h[j - 1] = t;
        }
        if (x > o->level)
            o->level = o->hist[0][i].level;
    }
    o->pitch = o->hist[0][0].freq;
}

static inline float extrapolate(const float *t)
{
    const float *u = t + 1;
    const float a = *t, b = *u;
    const float acc = (a - (b + b) + t[2]) * 0.5f;
    const float slope = b - a - acc * 3.0f;

    return a - acc - slope;
}

static inline void check_track(PitchState *o)
{
    int i, n = 50 / o->step;

    if (n > 2)
        n = 2;
    o->valid = 1;
    for (i = 0; i < n; i++) {
        if (ABS(o->track[i] - 217.0f) > 2.5f) {
            o->valid = 0;
            i = n;
        }
    }
}

static inline void decide(PitchState *o)
{
    float guess, mean, diff, freq, level;
    int i, n;

    guess = extrapolate(o->track);
    if (guess < 0.0f || guess > 580.0f)
        guess = 0.0f;
    mean = 0.0f;
    for (i = 0; i < 3; i++)
        mean += o->track[i];
    mean *= 0.3333333f;
    o->dev = 0.0f;
    for (i = 0; i < 3; i++) {
        diff = o->track[i] - mean;
        o->dev += ABS(diff);
    }
    o->dev *= 0.3333333f;
    diff = ABS(o->track[0] - o->track[1]);
    if (diff < o->track[0] * 0.05f && o->dev > o->mean * 0.06f && o->hist[0][0].level > o->low && o->hist[1][0].level > o->low) {
        guess = o->track[1] - o->track[0];
        o->dev = diff;
        guess += o->track[1];
    }
    if (o->level > o->high) {
        o->voiced = 1;
    } else if (o->level > o->low) {
        nearest(o->hist[0], guess, &freq, &level);
        diff = ABS(o->pitch - mean);
        if (o->average > o->low >> 1 && diff < guess * 0.1f) {
            if (diff < o->mean * 0.07f && o->dev < o->mean * 0.1f)
                o->voiced = 1;
            if (o->average > o->low)
                o->voiced = 1;
        } else {
            diff = freq - guess;
            if (o->average > o->low && ABS(diff) < guess * 0.1f) {
                o->voiced = 1;
                o->pitch = freq;
            }
        }
    }
    if (o->dev < o->mean * 0.06f && o->average > o->low) {
        nearest(o->hist[0], guess, &freq, &level);
        if (level > o->high * 0.3f) {
            diff = freq - guess;
            if (ABS(diff) < guess * 0.08f)
                o->pitch = freq;
        }
        if (o->average > o->high >> 1) {
            diff = o->pitch - mean;
            if (ABS(diff) < guess * 0.1f)
                o->voiced = 1;
            diff = o->pitch - guess;
            if (ABS(diff) < guess * 0.05f)
                o->voiced = 1;
        }
    }
    memmove(&o->track[1], &o->track[0], 2 * sizeof(float));
    o->track[0] = o->pitch;
    check_track(o);
    if (o->voiced) {
        o->mean = (o->mean * 5.0f + o->pitch) / 6.0f;
        o->age = 0;
    }
    o->average = (o->average * 2 + o->level) / 3;
}

int pitch_step(Complex *spec, SseFrame *f, PitchState *o, PitchOut *out, int busy, int start)
{
    char active = f->f55;
    float *w = o->work;
    int i;

    o->voiced = 0;
    if (start != 0 && busy == 0) {
        if (o->high0 == 0) {
            o->hold = o->time / o->step + 1;
            o->high0 = o->high;
            o->low0 = o->low;
            o->high = o->high * o->drop;
            o->low = o->low * o->drop;
        } else {
            o->hold = o->time / o->step + 1;
            o->high = o->high0 * o->drop;
            o->low = o->low0 * o->drop;
        }
    }
    if (o->hold > 0 && busy == 0) {
        {
            const float r = (float)(o->high0 - o->high) / o->hold / o->high0;

            o->high += (int)(o->high * r);
        }
        {
            const float r = (float)(o->low0 - o->low) / o->hold / o->low0;

            o->low += (int)(o->low * r);
        }
        o->hold--;
    }
    if (o->hold == 0) {
        if (o->high0 != 0) {
            o->high = o->high0;
            o->low = o->low0;
        }
        o->high0 = 0;
        o->low0 = 0;
    }
    if (f->f52 && o->hold <= 0)
        adapt_params(o, f->f4c);
    if (o->age <= 29999)
        o->age += o->step;
    if (f->f56)
        active = 0;
    for (i = 2; i > 0; i--)
        memcpy(o->hist[i], o->hist[i - 1], sizeof(o->hist[0]));
    memset(o->hist[0], 0, sizeof(o->hist[0]));
    for (i = 0; i <= 6; i++)
        o->hist[0][i].freq = 0.0f;
    if (o->restart)
        o->restart = 0;
    else
        spectral_overlap(spec, o->f368, o->n + 1, o->f416, o->f428, o->f420, o->f424, o->f444);
    if (!active) {
        o->last = o->pitch;
        o->average = (unsigned int)(o->average * 3 + 2) >> 2;
        o->pitch = 0.0f;
        o->valid = 0;
        memmove(&o->track[1], &o->track[0], 2 * sizeof(float));
        o->track[0] = 0.0f;
        out->f8 = o->last * 1000.0f;
        out->fc = 0;
        out->f18 = 0;
        fill_one(w, 0.0f, o->size);
    } else {
        correlate((const float *)spec, f, o, w);
        {
            const float c2 = o->c2, c1 = o->c1, c0 = o->c0;
            int m;

            for (m = 0; m < o->count; m++) {
                const float x = m + o->first;

                w[m] = w[m] * (x * (x * c2 + c1) + c0);
            }
        }
        find_peaks(o, w, o->delta);
        track_harmonics(o);
        decide(o);
        out->f8 = o->last * 1000.0f;
        out->fc = o->level;
        o->last = o->pitch;
        out->f18 = o->voiced;
    }
    out->f14 = o->valid;
    out->f0 = o->pitch * 1000.0f;
    out->f4 = o->mean;
    out->fe = o->average;
    out->f10 = o->age;
    if (o->taps && o->taps[1])
        o->taps[1]->fn(o->taps[1]->id, 0, 1, 6, &o->pitch, o->taps[1]->user);
    if (o->taps && o->taps[0])
        o->taps[0]->fn(o->taps[0]->id, 0, 1, 4, &o->voiced, o->taps[0]->user);
    if (o->taps && o->taps[2])
        o->taps[2]->fn(o->taps[2]->id, 0, 1, 4, &o->valid, o->taps[2]->user);
    return 0;
}
