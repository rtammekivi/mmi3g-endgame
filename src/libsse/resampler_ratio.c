#include "sse.h"
typedef struct {
    float *f0;
    short f4;
} Vec;

typedef struct {
    Vec *f0;
    const short *f4;
    short *f8;
    short h12, h14;
    short h16, h18, h20;
} Ratio;

typedef struct {
    int f0, f4;
    short h8, h10;
    int f12;
} RatioIn;

extern int mem_bytes(SseMem *m, int n, void **out);
extern int vec_new2(SseMem *m, int n, Vec **out);
extern int deref_call(void *o);
static const short taps7[19] = { 3, 14, 278, 557, 278, -29008, 14188, 14, 280, 558, 278, -29098, 15561, 14, 276, 555, 278, -29439, 13402, };
static const short taps6[19] = { 3, 14, 373, 745, 373, -28161, 13869, 14, 379, 751, 373, -28018, 15441, 14, 366, 739, 373, -28878, 12960, };
static const short taps5[19] = { 3, 14, 529, 1062, 533, -26819, 13424, 14, 537, 1070, 533, -26232, 15277, 14, 533, 1066, 533, -28046, 12332, };
static const short taps4[19] = { 3, 14, 824, 1648, 824, -24571, 12801, 14, 854, 1678, 824, -23119, 15053, 14, 795, 1619, 824, -26754, 11417, };
static const short taps3[19] = { 3, 14, 1425, 2849, 1425, -20338, 11910, 14, 1469, 2893, 1425, -17118, 14759, 14, 1382, 2806, 1425, -24511, 9989, };
static const short taps2[19] = { 3, 15, 6325, 12651, 6325, -19004, 21263, 15, 6325, 12651, 6325, -4933, 28926, 14, 3163, 6325, 3163, -19026, 7212, };
static inline int err(int a, int b)
{
    int e = a;

    e -= b;
    e <<= 10;
    e /= b;
    if (e < 0)
        e = -e;
    return e;
}

int resampler_ratio(SseMem *m, const RatioIn *in, Ratio **pp, int *out, short *up, short *down)
{
    int ret;
    int n;
    Ratio *r;
    short i, j;
    int bi, bj, best;

    if (pp == 0 || in == 0) {
        ret = 0x101;
        goto out;
    }
    if (*pp != 0) {
        ret = 0x104;
        goto out;
    }
    ret = mem_bytes(m, 24, (void **)pp);
    if (ret != 0)
        goto out;
    bi = 1;
    bj = 1;
    r = *pp;
    best = ((in->f0 - in->f4) << 10) / in->f4;
    best = abs(best);
    for (i = 1; i <= 7; i++) {
        for (j = 1; j <= 7; j++) {
            int e = ((i * in->f0 - j * in->f4) << 10) / (j * in->f4);

            e = abs(e);
            if (e * 10 < best * 9) {
                best = e;
                bj = j;
                bi = i;
            }
        }
    }
    r->h16 = bi;
    r->h18 = bj;
    r->h20 = in->f12;
    r->f4 = 0;
    n = bi;
    if (bj > bi)
        n = bj;
    switch (n) {
    case 2:
        r->f4 = taps2;
        break;
    case 3:
        r->f4 = taps3;
        break;
    case 4:
        r->f4 = taps4;
        break;
    case 5:
        r->f4 = taps5;
        break;
    case 6:
        r->f4 = taps6;
        break;
    case 7:
        r->f4 = taps7;
        break;
    default:
        ret = 0x111;
        break;
    }
    if (ret == 0) {
        if (in->h8 == 0)
            r->h12 = bj << 7;
        else
            r->h12 = in->h8;
        if (in->h10 == 0)
            r->h14 = r->h12 * bi / bj;
        else
            r->h14 = in->h10;
        if (bi * r->h12 != bj * r->h14)
            ret = 0x10f;
    }
    if (ret == 0)
        ret = mem_alloc(m, bj * r->h14, 2, (void **)&r->f8);
    if (ret == 0)
        ret = vec_new2(m, *r->f4, &r->f0);
    if (ret == 0) {
        if (out != 0)
            *out = in->f0 * bi / bj;
        if (up != 0)
            *up = r->h12;
        if (down != 0)
            *down = r->h14;
        ret = deref_call(r);
    }
    out: return ret;
}
