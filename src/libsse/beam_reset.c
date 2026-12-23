#include "sse.h"

typedef struct {
    float *power, *smooth;
    float f8;
    float peaks[7];
    float floors[7];
    int hold;
} Channel;

typedef struct {
    int f0, n;
    int f8, f12, f16, f20, f24, f28, f32, f36, f40, f44, f48, channels;
    Channel *channel;
    float **f60;

    struct {
        char pad0[24];
        Complex **f24;
        char pad1[12];
        int f40;
        Complex ***f44;
        Complex ***f48;
    } sub;

    char pad2[8];

    struct {
        int f0, f4, f8;
    } state;
} Beam;

extern void fill_one(float *p, float v, int n);
extern void fill_float(Complex *p, float v, int n);

int beam_reset(Beam *s)
{
    int i, j;
    int ret = 0;

    if (s == 0)
        ret = 0x102;
    else {
        s->state.f4 = 0;
        s->state.f8 = 0;
        for (i = 0; i < s->channels; i++) {
            fill_one(s->channel[i].peaks, 0.0f, 7);
            fill_one(s->channel[i].floors, 0.0f, 7);
            fill_one(s->channel[i].power, 0.0f, s->n);
            fill_one(s->channel[i].smooth, 0.0f, s->n);
            s->channel[i].hold = 0;
        }
        if (s->f48) {
            const float share = 1.0f / (float)s->f28;

            for (i = 0; i < s->f28; i++)
                fill_one(s->f60[i], share, s->n);
        }
        if (s->f36 != 1) {
            for (i = 0; i < s->f28; i++)
                for (j = 0; j < s->f20; j++) {
                    s->sub.f24[i][j].re = 1.0f;
                    s->sub.f24[i][j].im = 0.0f;
                }
        }
        for (i = 0; i < s->f28 - 1; i++)
            for (j = 0; j < s->sub.f40; j++) {
                fill_float(s->sub.f48[i][j], 0.0f, s->n);
                fill_float(s->sub.f44[i][j], 0.0f, s->n);
            }
    }
    return ret;
}
