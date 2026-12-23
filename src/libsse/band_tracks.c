#include "sse.h"
typedef struct {
    float f0, f4, f8, f12, f16, f20, f24, f28, f32, f36;
    float f40, f44;
    int f48, f52, f56;
    float f60;
} Band;

typedef struct {
    int n;
    Band *rows;
} Bands;

typedef struct {
    float f0, base, f8, depth, curve, scale;
} Rolloff;

typedef struct {
    int (*f0)(int id, int a, int b, int type, void *data, void *arg);
    void *f4;
    unsigned short h8;
} Tap;

typedef struct {
    Tap *f0, *f4, *f8;
} Taps;

typedef struct {
    float *f0, *f4, *f8, *f12, *f16;
    Bands f20;
    int f28, f32;
    int f36;
    unsigned f40;
    int f44;
    float f48;
    float f52;
    float f56, f60, f64, f68, f72, f76, f80, f84, f88, f92, f96, f100, f104;
    Rolloff f108, f132;
    Taps *f156;
} Obj;
#include "level_math.h"
static __inline__ void to_level(const float x, float *const y)
{
    FloatBits u;
    short n;

    if (x > 0.001f) {
        u.f = x;
        n = (short)(((u.s.hi & 0x7f80) >> 7) - 126);
        u.s.hi = (u.s.hi & 0x807f) | 0x3f00;
        *y = (float)n * 301.03f - 808.53564f + (1228.801f - 422.2186f * u.f) * u.f;
    } else
        *y = -3000.0f;
}

void band_tracks(const Obj *const o, const Bands *const b, const unsigned n, const float *const level, const float *p, const float *floor, const float *acc)
{
    int i, j;
    Band *const rows = b->rows;

    for (i = 0; i < b->n; i++) {
        Band *const r = &rows[i];
        const float *const last = o->f16;
        float sf = 0.0f, sx = 0.0f, sq = 0.0f, sp = 0.0f, sa = 0.0f;
        const int off = r->f48;
        const int len = r->f56;
        const float k = r->f60;
        const float *l = level + off, *q = p + off, *a = last + off, *f = floor + off, *c = acc + off;
        float x, y;

        for (j = 0; j < len; j++) {
            sp += *q++;
            sa += *c++;
        }
        to_level(sp * k, &r->f0);
        to_level(sa * k, &r->f8);
        r->f12 = r->f0 - r->f8;
        r->f16 = 100000.0f;
        if (r->f12 > 0.0f) {
            for (j = 0; j < len; j++) {
                x = *l;
                if (*a > x)
                    x = *a;
                y = x - *f;
                sx += x;
                sf += *f;
                sq += y * y;
                l++;
                a++;
                f++;
            }
            y = (sx - sf) * k;
            r->f16 = sq * k - y * y;
            r->f16 = r->f16 > 0.0f ? r->f16 : 0.0f;
        }
        if (n <= 1)
            r->f4 = r->f0;
        {
            const float d = r->f0 - r->f4;

            r->f4 += o->f80 * d;
            r->f36 += o->f84 * (d * d - r->f36);
        }
        r->f20 += o->f48;
        if (r->f12 < o->f68)
            r->f20 = 0.0f;
    }
}
