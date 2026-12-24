#include "sse.h"

typedef struct {
    int f0, f4, f8, f12;
    float smooth;
    float fast_up, fast_down;
    float slow_up, slow_down;
    float grow_active, grow_idle;
    float fall;
    int lo, hi;
    char pad56[168];
    float ratio;
} Tuning;

extern void follow_mag(const Complex *src, float *dst, float up, float down, int n);
extern void fill_one(float *p, float v, int n);

static __inline__ void floor_update(short *active, short step, float *const floor, float level, float ref, float *out,
    int n, const float *mag, const Tuning *k)
{
    int i;
    float grow, d;
    const float a = k->smooth;
    const float r = 1.0f - a;
    const int lo = k->lo, hi = k->hi;
    const float fall = k->fall;

    out[0] = (mag[1] + mag[2]) * 0.5f;
    for (i = 1; i < n; i++)
        out[i] = mag[i] * a + r * out[i - 1];
    for (i = n - 2; i >= 0; i--)
        out[i] += (out[i + 1] - out[i]) * r;
    for (i = lo; i < hi; i++) {
        level += out[i];
        ref += floor[i];
    }
    if (level > k->ratio * ref) {
        if (*active <= 0x7cff)
            *active += step;
    } else
        *active = 0;
    if (*active > 2000)
        grow = k->grow_active;
    else
        grow = k->grow_idle;
    for (i = 0; i < n; i++) {
        d = out[i] - floor[i];
        if (d > 0.0f)
            floor[i] = floor[i] * grow;
        else {
            floor[i] += d * fall;
            floor[i] = floor[i] > 1.0f ? floor[i] : 1.0f;
        }
    }
}

void envelope_track(const Complex *in, float *fast, float *inverse, float *slow, float *floor, short *active, short *idle,
    int n, int frames, const short step, const Tuning *const k, const signed char *state, float *work)
{
    int i;
    const float slow_up = k->slow_up;
    const float fast_up = k->fast_up;
    const float fast_down = k->fast_down;
    const float slow_down = k->slow_down;

    follow_mag(in, fast, fast_up, fast_down, n);
    fast[0] = fast[1];
    if (!state[94]) {
        for (i = 0; i < n; i++) {
            inverse[i] = 1.0f;
            if (fast[i] > 1e-10f)
                inverse[i] = 1.0f / fast[i];
        }
        inverse[0] = inverse[1];
    } else
        fill_one(inverse, 0.0f, n);
    follow_mag(in, slow, slow_up, slow_down, n);
    if (frames > 10)
        floor_update(active, step, floor, 0.0f, 0.0f, work, n, fast, k);
    if (*active > 0)
        *idle = 0;
    else if (*idle <= 0x7cff)
        *idle += step;
}
