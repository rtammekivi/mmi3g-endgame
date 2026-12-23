#include "sse.h"

typedef struct {
    float *f0;
    float f4;
    int f8;
    int f12;
    int f16;
    int f20;
    float f24;
    float f28;
    int f32;
} Ramp;

extern int init_ramp(Ramp *o);

int ramp_new(SseMem *const m, const int attack, const int hold, const int release, const int rate, Ramp **const out)
{
    Ramp *o = 0;
    int ret = 0;

    if (out == 0)
        ret = 0x101;
    else if (*out != 0)
        ret = 0x104;
    else {
        *out = 0;
        if (rate <= 0)
            ret = 0x111;
        else if (attack < 1 || attack > 100)
            ret = 0x500;
        else if (hold <= 0)
            ret = 0x502;
        else if (release <= 0)
            ret = 0x503;
        else {
            ret = mem_bytes(m, sizeof(Ramp), (void **)out);
            o = *out;
            if (ret == 0) {
                o->f12 = attack * rate / 1000;
                o->f16 = hold * rate / 1000;
                o->f32 = release * rate / 1000;
                o->f24 = 1.0f / (float)o->f32;
                o->f28 = 1.0f / (float)o->f12;
                ret = mem_alloc(m, o->f12, sizeof(float), (void **)&o->f0);
            }
        }
    }
    if (ret == 0)
        ret = init_ramp(o);
    return ret;
}
