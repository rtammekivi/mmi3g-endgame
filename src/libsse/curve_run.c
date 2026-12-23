#include "sse.h"
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#include "level_math.h"
typedef struct {
    char p[20];
    float f20, f24, f28, f32;
    char p1[20];
    float f56, f60;
} P;

typedef struct {
    int f0;
    float *f4;
} Q;

int curve_run(short a, const short b, const float *const in, const P *p, const Q *q)
{
    int i;
    int done;
    float x, y, r, g;
    const float kb = p->f56, ka = p->f60, a0 = p->f24, a1 = p->f20, b0 = p->f32, b1 = p->f28;
    float *const out = q->f4;

    done = 0;
    for (i = a; i < b && !done; i++) {
        if (a0 > 0.0f) {
            x = (float)i * a1 + a0;
            if (!(x > 0.0f))
                x = 0.0f;
        } else
            x = 0.0f;
        if (b0 > 0.0f) {
            y = (float)i * b1 + b0;
            if (!(y > 0.0f))
                y = 0.0f;
        } else
            y = 0.0f;
        if (y > 0.0f) {
            r = x / y;
            x *= ka;
            y *= kb;
            if (1.0f > r)
                y *= r;
            x += y;
        }
        if (x > 5000.0f)
            out[i] = 0.0f;
        else if (x < 0.0f) {
            out[i] = in[i];
            done = 1;
        } else {
            g = level_ratio_inline(x * 0.02f);
            y = 1.0f - (1.0f - in[i]) * g;
            out[i] = y > 0.0f ? y : 0.0f;
        }
    }
    if (b - i > 0)
        StarRec_PAL_memcpy(out + i, in + i, (b - i) * 4);
    return done;
}
