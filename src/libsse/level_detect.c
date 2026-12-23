typedef struct {
    float f0[3];
    float level;
    char p16[48];
} Row;

typedef struct {
    unsigned n;
    Row *rows;
} Table;

typedef struct {
    char p0[32];
    Table *table;
    int f36;
    unsigned mode;
} Ctx;

typedef struct {
    int (*fn)(unsigned id, int a, int b, int c, void *p, int arg);
    int arg;
    unsigned short id;
} Hook;

typedef struct {
    Hook *hook[5];
} Hooks;

typedef struct {
    int on;
    float gain, ratio, rise, level;
    float past[3];
    char flag, held;
} Detect;

typedef struct {
    char p0[8];
    unsigned from, to;
    float mean, peak, up, down;
    char p32[16];
    float track, step_up, step_down;
    char p60[8];
    float on_level;
    char p72[8];
    float off_level;
    char active;
    Detect det;
    char p124[276];
    Hooks *hooks;
} Monitor;

typedef struct {
    float level, mean, peak;
    char p12[9];
    char active, f22, flag, held;
} Levels;

#define NOTIFY(k, t, p) \
    if (s->hooks && s->hooks->hook[k]) \
        s->hooks->hook[k]->fn(s->hooks->hook[k]->id, 0, 1, t, p, s->hooks->hook[k]->arg)
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define NONZERO(x) ((x) > 0.0f ? (x) > 1e-15f : (x) < -1e-15f)

static inline float smooth(const Table *const t, const float old, const float up, const float down)
{
    float x = 0.0f;
    float r = old;
    float e;
    unsigned i;

    for (i = 0; i < t->n; i++)
        x = x > t->rows[i].level ? x : t->rows[i].level;
    e = x - old;
    if (e > 1e-15f)
        r = old + up * e;
    else if (e < -1e-15f)
        r = old + down * e;
    return r;
}

static inline void range_peak(const Row *rows, unsigned from, unsigned to, float *out)
{
    float x = 0.0f;
    unsigned i;

    for (i = from; i <= to; i++)
        x = x > rows[i].level ? x : rows[i].level;
    *out = x;
}

static inline void track(float *const p, const float level, const float up, const float down)
{
    const float v = *p;

    if (MAX(v + v, v + 600.0f) > level) {
        if (v > level)
            *p = v - down;
        else if (v < level)
            *p = v + up;
    }
}

int level_detect(Ctx *c, Monitor *s, Levels *o)
{
    unsigned i;

    if (s->det.on != 0) {
        const Table *const t = c->table;
        Detect *const d = &s->det;
        const unsigned mode = c->mode;
        const int m = (int)t->n - 2 < 3 ? 3 : (int)t->n - 2;
        float v = 0.0f, x;
        const unsigned end = t->n - 1;
        const Row *const rows = t->rows;

        s->det.held = s->det.flag;
        x = v;
        if (mode <= 2)
            s->det.level = v;
        else {
            v = rows[end].level;
            for (i = 0; i < m; i++)
                x = rows[i].level > x ? rows[i].level : x;
            x = (v - x * d->ratio) * d->gain;
            x = x > 0.0f ? x : 0.0f;
            v = x / (x + 300.0f) - d->level;
            if (NONZERO(v)) {
                if (v > d->level)
                    d->level += d->rise * v;
                else
                    d->level += v * 0.9f;
            }
            d->level = d->level < 0.0f ? 0.0f : d->level > 1.0f ? 1.0f : d->level;
            d->past[0] = d->past[1];
            d->past[1] = d->past[2];
            d->past[2] = d->level;
            if (!(d->past[0] < 0.25f) && !(d->past[1] < 0.4f) && !(d->past[2] < 0.45f))
                d->flag = 1;
            else
                d->flag = 0;
        }
    } else
        s->det.level = 0.0f;
    s->mean = smooth(c->table, s->mean, s->up, s->down);
    range_peak(c->table->rows, s->from, s->to, &s->peak);
    {
        const float level = s->mean;

        s->active = level > (s->active ? s->off_level : s->on_level);
    }
    track(&s->track, s->mean, s->step_up, s->step_down);
    o->active = s->active;
    o->mean = s->mean;
    o->peak = s->peak;
    o->level = s->det.level;
    o->flag = s->det.flag;
    o->held = s->det.held;
    NOTIFY(0, 6, &o->mean);
    NOTIFY(1, 6, &o->p12);
    NOTIFY(4, 6, &s->track);
    NOTIFY(3, 0, &o->active);
    return 0;
}
