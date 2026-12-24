#include "sse.h"

typedef struct {
    Complex *f0;
    float *f4[5];
    float *f18;
    float *f1c;
    void *f20;
    int f24;
    int f28;
    int f2c;
    float f30;
    float f34;
    float f38;
    short f3c;
    short f3e;
    short f40;
    short f42;
    short f44;
    short f46;
    short f48;
    short f4a;
    float f4c;
    char f50;
    char f51;
    char f52;
    char f53;
    char f54;
    char f55;
    char f56;
    char f57;
    char f58;
    char f59;
    char f5a[4];
    char f5e[2];
} SseFrame;

typedef struct {
    int (*fn)(unsigned short id, int rows, int n, int type, void *data, void *user);
    void *user;
    unsigned short id;
} Tap;

typedef struct {
    float f0;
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
    int f48;
    float f52;
    float f56;
    float f60;
    float f64;
    float f68;
    float f72;
    float f76;
    float f80;
    float f84;
    float f88;
    float f92;
    int f96;
    int f100;
    float f104;
    float f108;
    float f112;
    float f116;
    float f120;
    float f124;
    int f128;
    float f132;
    float f136;
    float f140;
    float f144;
    float f148;
    float f152;
    float f156;
    float f160;
    float f164;
    float f168;
    float f172;
    float f176;
    float f180;
    float f184;
    float f188;
    float f192;
    float f196;
    float f200;
    float f204;
    float f208;
    float f212;
    float f216;
    float f220;
    float f224;
    float f228;
    float f232;
    float f236;
    float f240;
    float f244;
    float f248;
    float f252;
    float f256;
    float f260;
    float f264;
    float f268;
    float f272;
    float f276;
    float f280;
    short f284;
    char pad286[2];
    Complex **f288;
    Complex ***f292;
    Complex ***f296;
    Complex **f300;
    Complex *f304;
    Complex **f308;
    Complex *f312;
    Complex *f316;
    float ***f320;
    float ***f324;
    int *f328;
    float *f332;
    float **f336;
    float **f340;
    float *f344;
    float **f348;
    float *f352;
    float *f356;
    float *f360;
    float **f364;
    float **f368;
    float **f372;
    float **f376;
    float **f380;
    float **f384;
    float *f388;
    float **f392;
    float *f396;
    float *f400;
    float *f404;
    float *f408;
    int **f412;
    int *f416;
    int **f420;
    int *f424;
    int f428;
    int f432;
    int f436;
    int f440;
    int f444;
    int f448;
    int f452;
    int f456;
    int f460;
    int f464;
    short f468;
    char pad470[2];
    int f472;
    int f476;
    int f480;
    int f484;
    int *f488;
    int f492;
    float *f496;
    float f500;
    int f504;
    float f508;
    float f512;
    short f516;
    short f518;
    short f520;
    char pad522[2];
    short *f524;
    char f528;
    char pad529[3];
    float *f532;
    Tap **f536;
} Core;

typedef struct {
    Complex **f0;
    float *f4;
    void *f8;
    Complex ***f12;
    float f16;
    float f20;
    short f24;
    char f26;
    char f27;
} CoreOut;

#define ABS(x) ((x) > 0.0f ? (x) : -(x))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define TAP(tap, rows, n, type, data) \
    do { \
        if (o->f536 != 0) { \
            Tap *const *const t = &o->f536[tap]; \
            if (*t != 0) \
                (*t)->fn((*t)->id, rows, n, type, data, (*t)->user); \
        } \
    } while (0)

void power_update(const Complex *const src, Complex *const *const rows, float *const power, float *const inverse, int *pos,
    const int cur, const int n, const int count, const int invert);
void ring_filter(Complex *const *const a, Complex *const *const b, Complex *const dst, const int start, const int len,
    const int n);
void follow_mag(const Complex *const src, float *const dst, const float up, const float down, const int n);
void ring_gather(Complex *const *const a, Complex *const *const b, Complex *const dst, const int *const index, int d,
    const int n, const int rows);
void gather_diff(const Complex *const a, const Complex *const b, const Complex *const c, Complex *diff, Complex *dst,
    const int n, const int total, const int *index, const int count);
void follow_min(const float *const x, const float *const y, float *const dst, const int mode, const int n, const float up,
    const float down);
void band_coherence(const Complex *a, const Complex *b, float *g, float *h, const float *w, const int from, const int to, const void *o);
void coupling_track(const float *const ref, const float *const scale, const float *const peak, const float *noise,
    const float corr, const float down, const float up, const float *echo, const float *power, const float *floor,
    float *coupling, float *mean, int *count, const int *index, const int n, const void *o);
void leak_adapt(const float *const floor, const float *const error, const float *const power, const float *const gain,
    const float down, const float step, const float corr, const float *target, const float *noise, const float *noiseFloor,
    float *leak, float *weight, const int *count, const int n, const void *o);
void filter_swap(const Complex *const trial, Complex *saved, Complex *const *const bank,
    Complex *const *const savedBank, const float *power, const float *target, const float *noise, const float *error,
    float *savedError, const float *echo, const float *echoNoise, float *gain, float *weight, int *score, int *age,
    const int *index, const int bins, const int n, const void *params);
void gain_curve(const float *const a, const float *const b, const float *const scale, float *const dst, const int n,
    const int expand);
void ring_correct(Complex *const *const ring, Complex *const *const dst, const Complex *const error,
    const float *const power, const float *level, const float *floor, const float *noise, const float *step,
    const int *index, int cur, const int n, const void *o);
void ring_adapt(Complex *const *const ring, Complex *const *const dst, const Complex *const src, Complex *const tmp,
    const float *level, const float *floor, const float *gain, const float *weight, int d, const int n, const int rows);
void follow_peak(Complex *const *const rows, const int start, const int limit, const int count, int *const pos, const int n,
    float *const val, const float gain);
void copy_complex(Complex *dst, const Complex *src, int n);
void envelope_track(const Complex *in, float *fast, float *inverse, float *slow, float *floor, short *active, short *idle,
    int n, int frames, short step, const void *k, const SseFrame *state, float *work);
void wind_detect(const Complex *a, const Complex *b, const Complex *c, float *gain, float over, float *level, float *step,
    const float *lim, short *hold, short inc, float *const *xh, float *const *yh, int *index, int from, int to,
    const void *o, char *mask) __asm__("FUN_00010a48");

typedef struct {
    char pad0[228];
    float f228;
} Settings;

static inline void check_hold(const float *a, const float *b, const float *c, const float *d, short *hold, int n,
    const Settings *p)
{
    float sum = 0.0f;
    float total = 0.0f;
    int i;

    for (i = 0; i < n; i += 2) {
        if (a[i] < 0.699999988f)
            sum += b[i];
        else
            sum += c[i];
        total += d[i];
    }
    if (sum < p->f228 * total)
        *hold = 0;
}

static inline void swap_loud(Complex *e, const Complex *x, const float *level, const float *floor, int n, int *cnt)
{
    int i;

    for (i = 0; i < n; i++) {
        if (level[i] > floor[i]) {
            const float a = ABS(e[i].re) + ABS(e[i].im);
            const float b = (ABS(x[i].re) + ABS(x[i].im)) * 1.41f;

            cnt[i] = MAX(cnt[i] - 1, 0);
            if (a > b) {
                e[i] = x[i];
                cnt[i] += 2;
            }
        }
    }
}

int core_step(Complex **spec, Complex **ref, SseFrame *f, Core *o, CoreOut *out)
{
    float mean;
    int k;
    int adapt;
    float scale;
    float *w0;
    float *w1;
    float *w2;
    int i;

    scale = 1.0f / o->f452;
    w0 = o->f532;
    w1 = w0 + o->f444;
    mean = 0.0f;
    w2 = w1 + o->f444;
    adapt = 0;
    if (f->f59 == 0 && f->f51 != 0)
        adapt = 1;
    TAP(0, o->f452, o->f448, 9, spec);
    TAP(1, o->f456, o->f448, 9, ref);
    power_update(ref[0], o->f288, o->f332, w0, &o->f436, o->f432, o->f444, o->f48, 1);
    o->f504 = o->f432 - o->f492;
    if (o->f504 < 0)
        o->f504 += o->f48;
    envelope_track(o->f288[o->f504], o->f344, o->f352, o->f356, o->f360, &o->f518, &o->f520, o->f444, o->f440, o->f516,
              &o->f48, f, w2);
    out->f26 = o->f518 > 0;
    out->f24 = o->f520;
    for (i = 0; i < o->f444; i++)
        out->f4[i] *= o->f268;
    for (k = 0; k < o->f452; k++) {
        ring_filter(o->f288, o->f292[k], o->f300[k], o->f432, o->f444, o->f48);
        follow_mag(o->f300[k], o->f348[k], o->f0, o->f4, o->f444);
        if (o->f528 != 0) {
            check_hold(o->f380[k], o->f348[k], o->f364[k], o->f368[k], &o->f518, o->f444, (const Settings *)&o->f48);
            if (o->f518 == 0)
                out->f26 = 0;
        }
        ring_gather(o->f288, o->f296[k], o->f304, o->f424, o->f432, o->f428, o->f48);
        gather_diff(spec[k], o->f300[k], o->f304, o->f308[k], o->f312, o->f444, o->f448, o->f424, o->f428);
        follow_mag(o->f308[k], o->f336[k], o->f0, o->f4, o->f444);
        follow_mag(spec[k], o->f364[k], o->f16, o->f20, o->f444);
        follow_mag(o->f312, o->f340[k], o->f8, o->f12, o->f428);
        if (f->f5a[k] == 0 && f->f5e[0] == 0)
            follow_min(o->f364[k], o->f336[k], o->f368[k], o->f440, o->f444, o->f24, o->f28);
        if (out->f26 != 0)
            band_coherence(spec[k], o->f300[k], &o->f396[k], &o->f400[k], o->f368[k], o->f460, o->f464, (void *)&o->f48);
        else {
            o->f396[k] = 0.0f;
            o->f400[k] = 0.0f;
        }
        wind_detect(spec[k], o->f308[k], o->f300[k], o->f372[k], o->f396[k], &o->f404[k], &o->f408[k], o->f368[k],
                    &o->f524[k], o->f516, o->f320[k], o->f324[k], &o->f328[k], o->f460, o->f464, &o->f48, (char *)w2);
        if (f->f5a[k] == 0 && f->f5e[0] == 0)
            coupling_track(o->f344, o->f352, o->f356, o->f360, o->f400[k], o->f32, o->f36, o->f336[k], o->f364[k],
                           o->f368[k], o->f384[k], &o->f388[k], &o->f416[k], o->f424, o->f428, (void *)&o->f48);
        if (adapt != 0 && f->f5e[0] == 0) {
            for (i = 0; i < o->f444; i++)
                w1[i] = o->f344[i] * o->f388[k];
            leak_adapt(o->f344, o->f348[k], w1, o->f352, o->f40, o->f44, o->f396[k], o->f336[k], o->f368[k], o->f360,
                       o->f376[k], o->f380[k], &o->f416[k], o->f444, (void *)&o->f48);
            filter_swap(o->f308[k], o->f312, o->f292[k], o->f296[k], o->f344, o->f352, o->f360, o->f336[k], o->f340[k],
                        o->f364[k], o->f368[k], o->f376[k], o->f380[k], o->f412[k], o->f420[k], o->f424, o->f444,
                        o->f428, (void *)&o->f48);
            gain_curve(o->f344, o->f336[k], o->f376[k], o->f392[k], o->f444, f->f40);
            ring_correct(o->f288, o->f296[k], o->f312, o->f344, w1, o->f360, o->f368[k], w0, o->f424, o->f432, o->f428,
                         (void *)&o->f48);
            ring_adapt(o->f288, o->f292[k], o->f308[k], o->f316, w1, o->f368[k], w0, o->f392[k], o->f432, o->f444,
                       o->f48);
            follow_peak(o->f292[k], o->f472, o->f476, o->f480, &o->f488[k], o->f484, &o->f496[k], o->f152);
        }
        {
            for (i = 0; i < o->f444; i++) {
                const Complex *const z = o->f300[k];
                float x = (ABS(z[i].re) + ABS(z[i].im)) * o->f380[k][i];

                if (x > out->f4[i])
                    out->f4[i] = x;
                x = o->f344[i] * o->f376[k][i];
                if (x > out->f4[i])
                    out->f4[i] = x;
            }
        }
        swap_loud(o->f308[k], spec[k], o->f344, o->f360, o->f444, o->f420[k]);
        if (f->f59 != 0) {
            o->f308[k][0].re = 0.0f;
            o->f308[k][0].im = 0.0f;
            copy_complex(o->f308[k] + 1, spec[k] + 1, o->f448 - 1);
        }
    }
    out->f20 = 0.0f;
    out->f16 = 0.0f;
    for (k = 0; k < o->f452; k++) {
        out->f16 += o->f396[k];
        out->f20 += o->f404[k];
    }
    out->f16 *= scale;
    out->f20 *= scale;
    o->f500 = 0.0f;
    for (k = 0; k < o->f452; k++)
        o->f500 += o->f496[k];
    o->f500 *= scale;
    if (o->f508 + o->f500 - (int)o->f500 > 0.5f)
        o->f508 = 0.100000001f;
    else
        o->f508 = -0.100000001f;
    o->f492 = (int)(o->f500 + o->f508 + 0.5f);
    for (i = 3; i < o->f444 - 3; i++)
        mean += o->f380[0][i];
    mean = mean / (o->f444 - 6);
    out->f27 = ((out->f20 < 1.0f || mean > o->f280) && out->f26 != 0) || o->f440 <= o->f284;
    o->f432++;
    if (o->f432 == o->f48)
        o->f432 = 0;
    if (o->f440 < 3000)
        o->f440++;
    TAP(2, o->f452, o->f448, 9, o->f308);
    TAP(3, 0, o->f444, 6, o->f344);
    TAP(23, 0, o->f444, 6, o->f356);
    TAP(22, 0, o->f444, 6, w1);
    TAP(4, 0, o->f444, 6, o->f360);
    TAP(5, o->f452, o->f444, 6, o->f364);
    TAP(6, o->f452, o->f444, 6, o->f368);
    TAP(7, o->f452, o->f444, 6, o->f336);
    TAP(8, 0, o->f452, 6, o->f388);
    TAP(9, 0, o->f452, 4, o->f416);
    TAP(10, o->f452, o->f444, 6, o->f376);
    TAP(24, o->f452, o->f444, 6, o->f380);
    TAP(11, o->f452, o->f428, 4, o->f412);
    TAP(12, o->f452, o->f444, 6, o->f392);
    TAP(13, 0, o->f452, 6, o->f396);
    TAP(25, 0, o->f452, 6, o->f400);
    TAP(14, 0, o->f452, 6, o->f496);
    TAP(15, 0, 1, 4, &o->f492);
    TAP(17, 0, o->f456, 0, &out->f26);
    TAP(18, 0, o->f444, 6, o->f320[0][0]);
    TAP(19, 0, o->f444, 6, o->f324[0][0]);
    TAP(20, o->f452, o->f444, 6, o->f372);
    TAP(21, 0, o->f452, 6, o->f404);
    TAP(26, 0, 1, 0, &out->f27);
    TAP(27, 0, 1, 6, &mean);
    return 0;
}
