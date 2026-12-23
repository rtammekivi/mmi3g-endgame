#include "sse.h"

extern void vec_mag2(float *, const Complex *, int);
extern void vec_log(const float *, float *, int);

typedef struct {
    int (*fn)(int, int, int, int, void *, int);
    int f4;
    unsigned short id;
} Hook;

typedef struct {
    Hook *h[10];
} Hooks;

typedef struct {
    int n;
    float up, down;
    float *mag, *smooth, *logs;
    Hooks *hooks;
} Tracker;

typedef struct {
    float *mag, *smooth, *logs;
} Levels;

typedef struct {
    char pad0[40];
    int tracking;
} Params;

#define ABS(a) ((a) > 0.0f ? (a) : -(a))
#define CALL_HOOK(k, data)                                                                                           \
    if (t->hooks && t->hooks->h[k])                                                                                    \
    t->hooks->h[k]->fn(t->hooks->h[k]->id, 0, t->n, 6, data, t->hooks->h[k]->f4)

int spectrum_levels(
    const Complex *const spectrum, const Params *const params, const Tracker *const t, Levels *const out)
{
    int i;
    float diff;
    float *const mag = t->mag;
    float *const smooth = t->smooth;
    float *const logs = t->logs;
    const float up = t->up, down = t->down;

    vec_mag2(mag, spectrum, t->n);
    if (params->tracking == 0) {
        for (i = 0; i < t->n; i++)
            smooth[i] = ABS(spectrum[i].re) + ABS(spectrum[i].im);
    } else {
        for (i = 0; i < t->n; i++) {
            diff = ABS(spectrum[i].re) + ABS(spectrum[i].im) - smooth[i];
            if (diff > 1.0e-15f)
                smooth[i] += diff * up;
            else if (diff < -1.0e-15f)
                smooth[i] += diff * down;
        }
    }
    vec_log(mag, logs, t->n);
    out->mag = mag;
    out->smooth = smooth;
    out->logs = logs;
    CALL_HOOK(0, mag);
    CALL_HOOK(1, smooth);
    CALL_HOOK(9, logs);
    return 0;
}
