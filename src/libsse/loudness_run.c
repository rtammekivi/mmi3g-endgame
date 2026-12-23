#include "sse.h"
typedef struct {
    int f0, f4, f8;
    void *f12, *f16, *f20, *f24, *f28, *f32;
    float *f36, *f40, *f44;
    int f48, f52, f56;
    float f60, f64, f68, f72, f76, f80, f84, f88, f92, f96, f100, f104, f108, f112, f116, f120, f124, f128, f132, f136, f140, f144, f148, f152, f156, f160, f164, f168, f172, f176, f180, f184, f188, f192, f196, f200, f204, f208, f212, f216, f220, f224;
} Obj;

extern void biquad(void *s, const void *c, float *x, int n);
#define ABS(x) ((x) > 0.0f ? (x) : -(x))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
static __inline__ float larger(float a, float b)
{
    if (!(a > b))
        a = b;
    return a;
}

void loudness_run(float *x, Obj *o)
{
    int n = o->f0;
    float peak = 0.0f;
    int i, j, k, m, pos;
    float a;

    StarRec_PAL_memcpy(o->f40, x, n * 4);
    biquad(o->f24, o->f20, o->f40, n);
    pos = o->f52;
    for (i = 0; i < n; i++)
        o->f36[i] = o->f40[i] * o->f44[pos++];
    pos++;
    if (pos >= n) {
        pos -= o->f56;
        if (pos >= o->f48)
            pos -= o->f48;
    }
    o->f52 = pos;
    biquad(o->f32, o->f28, o->f36, n);
    k = o->f4;
    if (k > n)
        k = n;
    for (j = 0; j < k - 1; j++) {
        a = ABS(x[j]);
        if (a > peak)
            peak = a;
        o->f8++;
    }
    for (i = 0; i < n; i++) {
        if (j < n - 1)
            j++;
        a = ABS(x[j]);
        if (a > peak)
            peak = a;
        a = ABS(x[i]);
        o->f140 += o->f124 * (a - o->f140);
        a = ABS(o->f40[i]);
        o->f144 += o->f128 * (a - o->f144);
        if (o->f8 >= o->f4) {
            if (peak > o->f92) {
                const float u = o->f80 * peak;
                const float v = o->f84 * o->f92;

                o->f96 = larger(u, v);
            } else
                o->f96 = o->f88 * o->f92;
            o->f92 = o->f96;
            peak = 0.0f;
            o->f104 = o->f64 / (2.0f * o->f68 * o->f96 + 1e-9f);
            o->f100 = o->f60 - o->f104 * o->f96;
            {
                const float l = o->f140;
                const float d = (o->f164 > l ? o->f156 : o->f148) * o->f164;

                o->f164 = MAX(o->f172, d);
            }
            if (o->f140 > o->f196 * o->f164)
                o->f180 += o->f188 * (1.0f - o->f180);
            else
                o->f180 += o->f188 * (o->f192 - o->f180);
            {
                const float l = o->f144;
                const float d = (o->f168 > l ? o->f160 : o->f152) * o->f168;

                o->f168 = MAX(o->f176, d);
            }
            if (o->f212 * 1.4f > o->f168) {
                o->f216 *= o->f132;
                if (o->f216 > 1.0f)
                    o->f216 = 1.0f;
            }
            if (o->f168 * 1.4f > o->f212) {
                o->f216 *= o->f136;
                if (o->f216 < 0.01f)
                    o->f216 = 0.01f;
            }
            if (o->f208 * o->f144 > o->f140)
                o->f184 += o->f188 * (1.0f - o->f184);
            else
                o->f184 += o->f188 * (0.1f - o->f184);
            o->f8 = 0;
            o->f220 = 1.0f / (1.0f - o->f204 * o->f180 * o->f216);
            o->f224 = 1.0f - o->f220;
        }
        {
            const float y = (o->f104 * x[i] + o->f100) * x[i];
            const float t = o->f76 * (o->f108 - y) + o->f72 * o->f112;

            o->f108 = y;
            o->f112 = t;
        }
        o->f40[i] = o->f112 * o->f180 * o->f116;
        {
            const float y = x[i];

            x[i] = o->f220 * y + o->f224 * o->f200 + o->f180 * o->f180 * o->f184 * o->f120 * o->f216 * o->f36[i];
            o->f200 = y;
        }
        o->f8++;
    }
    biquad(o->f16, o->f12, o->f40, n);
    for (i = 0; i < n; i++)
        x[i] += o->f40[i];
}
