typedef struct {
    float re, im;
} Complex;

typedef struct {
    int (*fn)(int id, int a, int count, int type, const void *data, void *context);
    void *context;
    unsigned short id;
} Hook;

typedef struct {
    Hook *hook[5];
} Hooks;

typedef struct {
    int low, size, channels, mode, bypass;
    float **weights;
    float *mix;
    float *power, *floor;
    float ratio;
    unsigned short floorCount;
    float excess, damp, step;
    float **gain, **level;
    int count;
    Complex **rows;
    float slope, coef, rate;
    float *smooth, *smoothPower, *spread;
    int first, last, bins;
    unsigned short hold, active;
    float peak;
    unsigned short holdMax;
    float lowLimit, highLimit, limit;
    unsigned short countMax, smoothFrames;
    unsigned frames;
    unsigned short edges[8];
    int trackLast;
    float floorMin, devMin;
    int trackHold;
    float highMin, highDevMax;
    float *floor0, *level0, *track0;
    float *floor1, *level1, *track1;
    int trackCount;
    float dev, mean, devHigh, meanHigh;
    int trackActive;
    float *trackLimit;
    int pad[5];
    float *work;
    Hooks *hooks;
} Suppressor;

typedef struct {
    int f0;
    Complex **rows;
    Complex *sum;
    float mean, active, upper, lower;
    unsigned char *flags;
} Frame;

extern void gain_track(Complex **, int, int, int, float, float, int, float, float, float *, float *, float *, float *, float *, float *, int *, float *, float *, float *, float *, int *, float *, float *);
extern void mul_rows(int, float **, Complex **, Complex **, int, int);
extern void mix_rows(Complex *, Complex *const *, int, int, int);
extern void copy_complex(Complex *, const Complex *, int);
extern void floor_track(const Complex *, float *, float *, float, unsigned char *, float *, unsigned short *, float *, float *, int, float, unsigned);
extern void equalize_channels(Complex **, Complex **, float **, float **, float, float *, int *, const unsigned short *, int);
extern void smooth_gains(Complex **, const Complex *, float *, float *, float, float, float, float *, int, int, int, float *, int, int, float *);
extern void gate_curve(float *, float, unsigned short *, unsigned short, float *, float, float, float, float, float, float *, unsigned short *, unsigned short, unsigned);
static inline void sum_rows(int cnt, const float *const w, Complex **rows, Complex *dst, int low, int size)
{
    int n = size - low;
    int i;

    if (cnt == 4) {
        const Complex *t0 = rows[0];
        const Complex *t1 = rows[1];
        const Complex *t2 = rows[2];
        const Complex *t3 = rows[3];

        for (i = 0; i < low; i++) {
            dst[i].re = (t0[i].re + t3[i].re) * w[i] + (0.5f - w[i]) * (t1[i].re + t2[i].re);
            dst[i].im = (t0[i].im + t3[i].im) * w[i] + (0.5f - w[i]) * (t1[i].im + t2[i].im);
        }
    } else {
        mix_rows(dst, rows, cnt, 0, low);
    }
    if (n > 0)
        copy_complex(dst + low, rows[0] + low, n);
}

int suppressor_step(Complex **rows, int track, Suppressor *o, Frame *s, float mean, float excess)
{
    int i;

    if (track)
        gain_track(rows, o->channels, o->low, o->trackLast, o->floorMin, o->devMin, o->trackHold, o->highMin, o->highDevMax, o->floor0, o->level0, o->track0, o->floor1, o->level1, o->track1, &o->trackCount, &o->dev, &o->mean, &o->devHigh, &o->meanHigh, &o->trackActive, o->trackLimit, o->work);
    if (o->bypass == 0) {
        mul_rows(o->channels, o->weights, rows, s->rows, o->low, o->size);
        sum_rows(o->channels, o->mix, s->rows, s->sum, o->low, o->size);
    } else {
        for (i = 0; i < o->channels; i++)
            copy_complex(s->rows[i], rows[i], o->size);
        copy_complex(s->sum, s->rows[0], o->size);
    }
    if (o->mode == 2) {
        if (o->bypass == 0) {
            floor_track(s->sum, o->power, o->floor, o->ratio, s->flags, &o->excess, &o->floorCount, &o->damp, &o->step, o->low, s->active, o->frames);
            equalize_channels(o->rows, s->rows, o->gain, o->level, o->excess, &o->rate, &o->count, o->edges, o->channels);
            smooth_gains(s->rows, s->sum, o->smooth, o->smoothPower, o->damp, o->slope, o->coef, o->spread, o->first, o->last, o->smoothFrames, &s->mean, o->channels, o->size, o->work);
            if (o->smoothFrames < 30000)
                o->smoothFrames++;
        } else {
            s->mean = mean;
            o->excess = excess;
        }
        gate_curve(&s->upper, o->peak, &o->hold, o->holdMax, &s->lower, o->lowLimit, o->highLimit, o->limit, s->mean, o->excess, &s->active, &o->active, o->countMax, o->frames);
    } else {
        s->mean = 1.0f;
        s->active = 1.0f;
        s->upper = 0.0f;
        s->lower = 0.0f;
    }
    if (o->frames < 100000000)
        o->frames++;
    if (o->mode == 2) {
        if (o->hooks && o->hooks->hook[0])
            o->hooks->hook[0]->fn(o->hooks->hook[0]->id, 0, 1, 6, &s->upper, o->hooks->hook[0]->context);
        if (o->hooks && o->hooks->hook[1])
            o->hooks->hook[1]->fn(o->hooks->hook[1]->id, 0, 1, 6, &s->lower, o->hooks->hook[1]->context);
        if (o->hooks && o->hooks->hook[2])
            o->hooks->hook[2]->fn(o->hooks->hook[2]->id, 0, 1, 6, &s->mean, o->hooks->hook[2]->context);
        if (o->hooks && o->hooks->hook[3])
            o->hooks->hook[3]->fn(o->hooks->hook[3]->id, 0, 1, 6, &o->excess, o->hooks->hook[3]->context);
        if (o->hooks && o->hooks->hook[4])
            o->hooks->hook[4]->fn(o->hooks->hook[4]->id, 0, o->bins, 6, o->smooth, o->hooks->hook[4]->context);
    }
    return 0;
}
