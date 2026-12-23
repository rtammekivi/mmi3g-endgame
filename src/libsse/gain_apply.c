#include "sse.h"
#include "level_math.h"

typedef struct {
    Complex in;
    Complex out;
    char pad0[20];
    float max;
    float min;
    float slope;
} Gain;

void gain_apply(Gain *o, const float level)
{
    if (o->slope != 0.0f) {
        const float x = level < o->min ? o->min : level > o->max ? o->max : level;
        const float gain = level_ratio_inline((o->max - x) / (o->max - o->min) * o->slope);

        o->out.re = gain * o->in.re;
        o->out.im = gain * o->in.im;
    }
}
