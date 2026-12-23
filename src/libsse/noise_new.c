#include "sse.h"
typedef struct {
    int rate;
    short mode;
    unsigned short half, h8, h10, h12, h14, h16, h18, h20, h22;
    long f24;
    const float *tones;
    short h32, h34, h36, h38, h40, h42, h44, h46, h48, h50;
    int f52, f56, f60;
} NoiseConfig;

typedef struct {
    char pad0[348];
    int rate, half, bins, f360, f364, f368, f372;
    long f376;
    float f380, f384;
    int f388;
    float f392;
    short h396, h398, h400, h402, h404, h406, h408, h410, h412, h414;
    void *f416, *f420, *f424;
    const float *shape;
    float tone[3];
    void *twiddle;
    int f448, f452, f456;
    short h460, h462;
    float f464, f468;
    short h472, h474;
    float f476, f480, f484, f488, f492, f496, f500, f504, f508, f512, f516, f520;
    int f524;
    short h528, h530, h532, h534;
    void *f536;
    int f540;
} Noise;

extern int tone_bin(const float *in, float *out);
extern void twiddle_init(void *dst, const int bin, const int size, const int n);
extern int noise_reset(Noise *);
static const float low_600[3] = {0.408859015f, -0.26652056f, 0.0559069514f};
static const float low_400[3] = {0.346586704f, -0.170692846f, 0.190340936f};
static const float low_300[3] = {0.363188088f, -0.236676872f, 0.049918741f};
static const float low_200_256[3] = {0.381289899f, -0.00341404998f, 0.278187871f};
static const float low_200_144[3] = {0.25f, -0.00260409992f, 0.212190613f};
static const float low_200_128[3] = {0.25f, -0.00260409992f, 0.212190613f};
static const float low_200_96[3] = {0.339531094f, -0.166536778f, 0.187016398f};
static const float low_100_128[3] = {0.381289899f, -0.00341404998f, 0.278187871f};
static const float low_100_72[3] = {0.250976503f, -0.00130544999f, 0.212753713f};
static const float low_100_64[3] = {0.250976503f, -0.00130544999f, 0.212753713f};
#define ALIGN8(x) (((x) + 7) & ~7)
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
int noise_new(SseMem *m, const NoiseConfig *cfg, Noise **out, void **mem)
{
    int ret;
    Noise *o = 0;

    if ((out == 0 | mem == 0) || cfg == 0)
        ret = 0x101;
    else if (*out != 0 && *mem != 0)
        ret = 0x104;
    else if ((*out != 0 && *mem == 0) || (*out == 0 && *mem != 0))
        ret = 0x101;
    else if (cfg->h14 < cfg->h16 || cfg->rate > 63000 || cfg->h18 > cfg->h16 || cfg->h16 * 2 > 512)
        ret = 0x114;
    else {
        *out = 0;
        *mem = 0;
        ret = mem_bytes(m, 28, mem);
        if (ret == 0) {
            ret = mem_bytes(m, 544, (void **)out);
            o = *out;
        }
    }
    if (ret == 0) {
        int ratio, half;

        o->h406 = cfg->h16;
        o->f372 = cfg->h18;
        ratio = cfg->h14 / o->h406;
        half = cfg->half;
        o->f360 = cfg->h12;
        o->half = half;
        o->f368 = cfg->h8;
        o->f364 = cfg->h10;
        o->f376 = cfg->f24;
        o->bins = half / ratio;
        o->h400 = o->bins / 550;
        o->h402 = (half + 1) / ratio / 60;
        o->h402 = MIN(o->h402, o->h406);
        o->h404 = o->h402 - o->h400;
        if ((int)cfg->tones[0] > 13)
            o->shape = cfg->tones + 11;
        else {
            o->shape = 0;
            switch (cfg->h20) {
            case 0x100:
                switch (cfg->h12) {
                case 64:
                    o->shape = low_100_64;
                    break;
                case 72:
                    o->shape = low_100_72;
                    break;
                case 128:
                    o->shape = low_100_128;
                    break;
                }
                break;
            case 0x200:
                switch (cfg->h12) {
                case 96:
                    o->shape = low_200_96;
                    break;
                case 128:
                    o->shape = low_200_128;
                    break;
                case 144:
                    o->shape = low_200_144;
                    break;
                case 256:
                    o->shape = low_200_256;
                    break;
                }
                break;
            case 0x300:
                o->shape = low_300;
                break;
            case 0x400:
                o->shape = low_400;
                break;
            case 0x600:
                o->shape = low_600;
                break;
            }
            if (o->shape == 0) {
                ret = tone_bin(cfg->tones, o->tone);
                if (ret == 0)
                    o->shape = o->tone;
            }
        }
        if (ret == 0)
            ret = mem_alloc(m, o->f372 + 1, 8, &o->f416);
        if (ret == 0)
            ret = mem_alloc(m, o->f372 + 1, 8, &o->f420);
        if (ret == 0)
            ret = mem_alloc(m, o->f372 + 1, 8, &o->f424);
        if (ret == 0)
            ret = mem_alloc(m, o->f372 + 1, 8, &o->twiddle);
        if (ret == 0) {
            unsigned a = ALIGN8(cfg->h8 * 8);
            unsigned b = ALIGN8(cfg->h18 * 4) + ALIGN8(cfg->h18 * 2) + ((cfg->h16 * 4 + 15) & ~7);

            ret = mem_scratch(m, 1, MAX(a, b), &o->f536);
        }
        if (ret == 0) {
            twiddle_init(o->twiddle, o->f360 / ratio, o->h406, o->f372 + 1);
            o->rate = cfg->rate;
            o->h408 = 80000 / cfg->rate;
            o->h396 = cfg->mode;
            o->h472 = cfg->h38;
            o->f476 = cfg->h36 * 2.441406e-04f;
            o->f480 = cfg->h38;
            o->h460 = cfg->h34;
            o->f464 = cfg->h32 * 2.441406e-04f;
            o->f468 = cfg->h34;
            o->f484 = cfg->h40 * 9.765625e-04f;
            o->f488 = cfg->h42 * 9.765625e-04f;
            o->f492 = 1.0f / cfg->h44;
            o->f496 = cfg->h46;
            o->f500 = cfg->h46;
            o->f504 = cfg->h48 * 9.765625e-04f;
            o->f508 = cfg->f52 * 2.980232e-08f;
            o->f512 = cfg->f56 * 1.192093e-07f;
            o->f516 = cfg->f60 * 4.882813e-04f;
            o->f520 = 0.2f;
            o->f524 = -1;
            o->h528 = ret;
            o->h530 = ret;
            o->h532 = 300;
            ret = noise_reset(o);
        }
    }
    return ret;
}
