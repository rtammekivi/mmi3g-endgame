typedef struct {
    int (*f0)(int id, int a, int b, int type, void *data, void *arg);
    void *f4;
    unsigned short h8;
} Tap;

typedef struct {
    Tap *f0, *f4, *f8;
} Taps;

typedef struct {
    int f0, f4;
    float f8, f12;
    int f16, f20, f24;
    float f28, f32, f36, f40, f44, f48, f52, f56, f60, f64, f68, f72, f76, f80, f84, f88;
    Taps *f92;
} GainControl;

typedef struct {
    char pad0[68];
    short h68;
    char pad70[6];
    float f76;
    char b80, b81, b82, b83, b84;
} State;

extern int gain_apply(GainControl *o, float gain);
#define limit(x, lo, hi) ((lo) > (x) ? (lo) : ((x) > (hi) ? (hi) : (x)))
int track_gain(const State *s, GainControl *o, float **level, float peak)
{
    int ret = 0;
    short v;
    float g;

    o->f16 = 0;
    if (s->b82)
        gain_apply(o, s->f76 * 0.01f);
    if (s->b83 && !s->b84 && s->h68 > 150 && s->b81) {
        g = o->f60;
        if (o->f12 > peak)
            o->f76 += o->f72;
        if (peak > o->f8)
            o->f80 += o->f72;
        else if (o->f80 > 1e-10f)
            o->f80 *= o->f28;
        if (o->f76 > o->f84) {
            if (o->f56 > g) {
                g += o->f48;
                g = limit(g, o->f68, o->f56);
            }
            o->f76 = 0.0f;
        } else if (o->f80 > o->f88) {
            if (g > o->f68) {
                g -= o->f52;
                g = limit(g, o->f68, o->f56);
            }
            o->f80 = 0.0f;
        }
        if (o->f20 < o->f24)
            o->f20++;
        o->f60 = g;
    } else {
        if (o->f76 > 1e-10f)
            o->f76 *= o->f28;
        if (o->f20 > 0)
            o->f20--;
    }
    o->f28 = 1.0f - (float)o->f20 / (float)o->f24 * o->f32;
    v = (short)(o->f60 * 100.0f);
    if (o->f92 != 0 && o->f92->f0 != 0)
        o->f92->f0->f0(o->f92->f0->h8, 0, 1, 2, &v, o->f92->f0->f4);
    if (o->f92 != 0 && o->f92->f4 != 0)
        o->f92->f4->f0(o->f92->f4->h8, 0, 1, 6, &o->f76, o->f92->f4->f4);
    if (o->f92 != 0 && o->f92->f8 != 0)
        o->f92->f8->f0(o->f92->f8->h8, 0, 1, 6, &o->f80, o->f92->f8->f4);
    return 0;
}
