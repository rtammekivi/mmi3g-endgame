#include "band_monitor.h"

extern void FUN_0001920c(int frames, const float *in, float *power, float *smooth, float *level, int *hold,
    float *peaks, float *floors, int n, float speed);
extern void channel_balance(short lo, short hi, const float *left, const float *left_floor, const float *right,
    const float *right_floor, float *state, float *gain_left, float *gain_right, char *active, float ratio);
extern void vec_cmp(int n, const float *a, const float *b, char *out, float limit);

#define NOTIFY(k, p) \
    if (s->hooks && s->hooks->hook[k]) \
        s->hooks->hook[k]->fn(s->hooks->hook[k]->id, 0, 1, 6, p, s->hooks->hook[k]->arg)

int band_monitor(const float *const *const in, BandMonitor *s, BandLevels *o)
{
    int i;

    for (i = 0; i < s->bands; i++)
        FUN_0001920c(s->frames, in[i], s->band[i].power, s->band[i].smooth, &s->band[i].level, &s->band[i].hold,
            s->band[i].peaks, s->band[i].floors, s->n, s->speed);
    o->level[0] = s->band[0].level;
    o->level[1] = s->band[1].level;
    channel_balance(s->low, s->high, s->band[0].power, s->band[0].smooth, s->band[1].power, s->band[1].smooth,
        &o->ratio, &o->low, &o->high, s->scratch, s->ratio);
    vec_cmp(s->n, s->band[0].power, s->band[0].smooth, o->flags[0], s->limits[0]);
    vec_cmp(s->n, s->band[1].power, s->band[1].smooth, o->flags[1], s->limits[1]);
    NOTIFY(0, &o->level[0]);
    NOTIFY(2, &o->low);
    NOTIFY(1, &o->level[1]);
    NOTIFY(3, &o->high);
    s->frames++;
    return 0;
}
