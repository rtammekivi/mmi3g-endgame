#include "level_math.h"

typedef struct {
    int (*fn)(unsigned short, int, int, int, void *, void *);
    void *f4;
    unsigned short id;
} Hook;

typedef struct {
    Hook *h[6];
} Hooks;

typedef struct {
    float f0[4];
    float f16;
    char p20[44];
} Row;

typedef struct {
    int n;
    Row *rows;
} Table;

typedef struct {
    char pad0[24];
    float *tab;
    char pad1[4];
    Table *t;
    char pad2[34];
    short f70;
    char pad3[8];
    char f80, f81, pad4, f83, f84, f85, pad5, f87;
} Ctx;

typedef struct {
    char f0;
    float f4;
    float f8;
    float f12;
    float f16;
    float f20;
    float f24;
    float f28;
    float f32;
    float f36;
    float f40;
    float f44;
    float f48;
    float f52;
    float f56;
    float f60;
    float f64;
    int f68;
    float f72;
    float f76;
    float f80;
    float f84;
    char f88;
} Sub;

typedef struct {
    int f0;
    int f4;
    float f8;
    float f12;
    float f16[16];
    float f80;
    int f84[12];
    int f132[12];
    char f180;
} Hist;

typedef struct {
    float f0;
    float f4;
    char pad8[8];
    float f16;
    char pad20[12];
    float f32;
    float f36;
    float f40;
    float f44;
    float f48;
    char pad52[72];
    Sub sub;
    Hist hist;
    Hooks *hooks;
} State;

typedef struct {
    char pad0[12];
    float f12;
    short f16, f18;
    char b20, pad21, b22, b23, b24, b25;
} Out;

extern void *StarRec_PAL_memmove(void *dst, const void *src, unsigned int size);
extern void clamp_adapt(void *o);

static __inline__ float larger(const float a, const float b, const State *o)
{
    float r;
    if (o->sub.f68 > 0) {
        const float s = o->sub.f48 / o->sub.f72;
        r = (b > a ? b : a) * s;
    } else
        r = b > a ? b : a;
    return r;
}

int adapt_step(Ctx *in, State *o, Out *out)
{
    float x, y, z;
    int r9;
    int hi;

    if (in->f80) {
        o->hist.f180 = in->f84;
        o->sub.f88 = in->f83;
        hi = in->f70;
        o->sub.f60 = (float)hi;
    } else {
        Hist *h = &o->hist;
        float *tab = in->tab;
        float a = 0.0f;
        float b = a;
        int k;

        h->f8 = h->f8 - h->f16[0];
        StarRec_PAL_memmove(&h->f16[0], &h->f16[1], 60);
        h->f16[15] = h->f12;
        for (k = 0; k < 12; k++) {
            a += tab[h->f84[k]];
            b += tab[h->f132[k]];
        }
        if (b == 0.0f)
            h->f8 = h->f8 + h->f16[0];
        else
            h->f8 = h->f8 + a / b;
        h->f12 = h->f8 * 0.0625f;
        if (h->f80 <= h->f12)
            h->f180 = 1;
        else if (h->f80 > h->f16[0] && h->f80 > h->f16[1])
            h->f180 = 0;

        if (out->b24 && !out->b23) {
            if (o->sub.f72 == 0.0f) {
                float g = o->sub.f64;
                float *p = &o->sub.f48;
                int n = (int)(o->sub.f80 / o->f4) + 1;
                z = *p;
                o->sub.f72 = z;
                *p = z * g;
                o->sub.f68 = n;
                o->sub.f76 = o->sub.f44;
                o->sub.f44 *= g;
            } else {
                o->sub.f68 = (int)(o->sub.f80 / o->f4) + 1;
                o->sub.f48 = o->sub.f72 * o->sub.f64;
                o->sub.f44 = o->sub.f76 * o->sub.f64;
            }
        }
        if (o->sub.f68 > 0 && !out->b23) {
            y = (float)o->sub.f68;
            o->sub.f48 += (o->sub.f72 - o->sub.f48) / y / o->sub.f72 * o->sub.f48;
            o->sub.f68--;
            o->sub.f44 += (o->sub.f76 - o->sub.f44) / y / o->sub.f76 * o->sub.f44;
        }
        if (o->sub.f68 == 0) {
            if (o->sub.f72 != 0.0f) {
                o->sub.f48 = o->sub.f72;
                o->sub.f44 = o->sub.f76;
            }
            o->sub.f72 = 0.0f;
            o->sub.f76 = 0.0f;
        }
        if (in->f85 != 0) {
            Sub *sub = &o->sub;
            Table *t = in->t;
            float prev = sub->f60;
            float sum1 = 0.0f;
            float sum2 = sum1;
            int i;
            float m;

            for (i = 0; i < t->n; i++) {
                float fx = (float)i;
                float w;
                if (fx > 0.0f) {
                    FloatBits u;
                    short n;
                    int h;
                    u.f = fx;
                    hi = u.s.hi;
                    n = (short)(((hi & 0x7f80) >> 7) - 126);
                    hi = (hi & (short)0x807f) | 0x3f00;
                    u.s.hi = hi;
                    u.f = (0.880079984664917f - 0.1984899938106537f * u.f) * u.f + 0.3176499903202057f;
                    h = n >> 1;
                    u.s.hi = (u.s.hi & 0x407f) | ((h + 126) << 7);
                    if (n != h * 2)
                        u.f *= 1.4142135f;
                    fx = u.f;
                } else
                    fx = 0.0f;
                w = fx - sub->f20;
                w *= w;
                w = 1.0f - sub->f28 * w;
                sum2 += w;
                sum1 += t->rows[i].f16 * w;
            }
            sum1 /= sum2;
            m = sum1 < sub->f36 ? sub->f36 : (sum1 > sub->f32 ? sub->f32 : sum1);
            m = (m - sub->f36) / sub->f40;
            if (sub->f88) {
                sub->f60 += sub->f56 * (m - prev);
                sub->f60 = sub->f60 < 1.0e-15f ? 1.0e-15f : sub->f60 > 1.0f ? 1.0f : sub->f60;
                sub->f88 = sub->f60 > sub->f48;
            } else {
                sub->f60 += sub->f52 * (m - prev);
                sub->f60 = sub->f60 < 1.0e-15f ? 1.0e-15f : sub->f60 > 1.0f ? 1.0f : sub->f60;
                sub->f88 = sub->f60 > sub->f44;
            }
        } else {
            o->sub.f60 = 0.0f;
            o->sub.f88 = 0;
        }
    }
    o->hist.f4++;
    if (o->hist.f180)
        o->hist.f0++;
    r9 = 0;
    if (in->f87 == 0 && in->f81 && o->sub.f88 && !o->hist.f180)
        r9 = 1;
    if (o->sub.f0 && o->sub.f88) {
        x = o->sub.f4 * o->f48;
        x = larger(x, o->sub.f16 + o->f48, o);
        z = o->f32;
        y = o->sub.f8 * z;
        y = larger(y, z - o->sub.f12, o);
        if ((y > x ? y : x) > o->f16) {
            o->sub.f60 = 0.0f;
            o->sub.f88 = 0;
        }
    }
    if (o->sub.f88) {
        o->sub.f84 = 0.0f;
        o->f44 = 0.0f;
    } else {
        o->sub.f84 += o->f4;
        o->f44 += o->f4;
    }
    {
        float *p44 = &o->f44;
        float *p16 = &o->f16;
        if (r9) {
            float d = *p16 - p16[4];
            if (d > 0.0f)
                p16[4] += o->f36 * d;
            else
                p16[4] += o->f40 * d;
        } else if (*p44 > 50.0f) {
            p16[4] -= 1.0f;
            p16[4] = p16[4] > o->f48 ? p16[4] : o->f48;
            *p44 = 0.0f;
        }
    }
    clamp_adapt(o);
    out->b20 = o->sub.f88;
    z = o->sub.f60 * 32768.0f;
    out->f16 = z < 0.0f ? 0 : z > 32767.0f ? 0x7fff : (short)z;
    z = o->sub.f84;
    out->f18 = z < 32767.0f ? (short)z : 0x7fff;
    out->b22 = r9;
    out->f12 = o->f32;
    out->b25 = o->hist.f180;
    if (o->hooks && o->hooks->h[2])
        o->hooks->h[2]->fn(o->hooks->h[2]->id, 0, 1, 0, &out->b20, o->hooks->h[2]->f4);
    return 0;
}
