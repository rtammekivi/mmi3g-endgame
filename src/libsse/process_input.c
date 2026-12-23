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
    float *f0;
    float *f4;
    float *f8;
    float *fc;
    float *f10;
    float *f14;
    void *f18;
    void *f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
} Stage;

typedef struct {
    char pad0[0xe];
    unsigned short fe;
    char pad10[0x16 - 0x10];
    unsigned short f16;
    char pad18[0x1a - 0x18];
    unsigned short f1a;
    char pad1c[0x20 - 0x1c];
    int f20;
    int f24;
    int f28;
    int f2c;
    int f30;
    char pad34[0x40 - 0x34];
    int f40;
    int f44;
    char pad48[0x50 - 0x48];
    int f50;
    char pad54[0x64 - 0x54];
    int f64;
    char pad68[0x78 - 0x68];
    int f78;
    char pad7c[0x84 - 0x7c];
    int f84;
    int f88;
    int f8c;
    char pad90[0x94 - 0x90];
    int f94;
    char pad98[0xa8 - 0x98];
    int fa8;
    char padac[0xb4 - 0xac];
    int fb4;
    char padb8[0xda - 0xb8];
    unsigned short fda;
    unsigned short fdc;
    char padde[0xe2 - 0xde];
    unsigned short fe2;
    unsigned short fe4;
    char pade6[0xe8 - 0xe6];
    unsigned short fe8;
    unsigned short fea;
    unsigned short fec;
    unsigned short fee;
    char padf0[0xf4 - 0xf0];
    unsigned short ff4;
    unsigned short ff6;
    void *ff8;
    void *ffc;
    void *f100;
    char pad104[0x10c - 0x104];
} SseConfig;

typedef struct {
    int (*fn)(unsigned short id, unsigned short channels, unsigned short n, int size, short **data, void *user);
    void *user;
    unsigned short id;
} Tap;

typedef struct {
    Tap *f0;
    Tap *f4;
    Tap *f8;
    void *fc;
    void *f10;
    Tap *f14;
} Taps;

typedef struct {
    Complex *f0;
    int f4;
    int f8;
    int fc;
} Spectrum;

typedef struct {
    Complex **f0;
    float *f4;
    Complex *f8;
    Complex ***fc;
    float f10;
    float f14;
    short f18;
    char f1a;
    char f1b;
} CoreOut;

typedef struct {
    int f0;
    void *f4;
    void *f8;
    float fc;
    float f10;
    float f14;
    float f18;
} BandLevels;

typedef struct {
    int f0;
    Complex **f4;
    Complex *f8;
    float fc;
    float f10;
    float f14;
    float f18;
    void *f1c;
} BeamOut;

typedef struct {
    float *f0;
    float *f4;
    float *f8;
    void *fc;
} Levels;

typedef struct {
    int f0;
    int f4;
    Complex *f8;
    float *fc;
    float *f10;
    float *f14;
    float *f18;
    float *f1c;
    float *f20;
    float f24;
} MixOut;

typedef struct {
    Complex *f0;
    float *f4;
    float *f8;
    float *fc;
    char f10[4];
} HighOut;

typedef struct {
    int f0;
    float f4;
    float f8;
    float fc;
    short f10;
    short f12;
    char f14;
    char f15;
    char f16;
    char f17;
    char f18;
    char f19;
} DetectOut;

typedef struct {
    int f0;
    int f4;
    int f8;
    short fc;
    char pad14[2];
    short f10;
    char pad18[2];
    int f14;
    int f18;
} PitchOut;

typedef struct {
    int magic;
    SseConfig cfg;
    SseFrame *f110;
    int f114;
    unsigned short f118;
    char pad11a[0x124 - 0x11a];
    int f124;
    int f128;
    char pad12c[0x134 - 0x12c];
    char f134[0x20c - 0x134];
    int f20c;
    int f210;
    int f214;
    char pad218[0x21c - 0x218];
    void **f21c;
    void **f220;
    Spectrum **f224;
    Spectrum **f228;
    char pad22c[0x230 - 0x22c];
    short **f230;
    void **f234;
    Levels **f238;
    void **f23c;
    Levels **f240;
    void *f244;
    DetectOut *f248;
    char pad24c[0x254 - 0x24c];
    void *f254;
    BandLevels *f258;
    void *f25c;
    BeamOut *f260;
    void *f264;
    BeamOut *f268;
    void *f26c;
    Complex **f270;
    void *f274;
    Complex **f278;
    void *f27c;
    MixOut *f280;
    char pad284[0x28c - 0x284];
    void *f28c;
    CoreOut *f290;
    PitchOut *f294;
    void *f298;
    void **f29c;
    short ***f2a0;
    short **f2a4;
    char pad2a8[0x2ac - 0x2a8];
    void *f2ac;
    void *f2b0;
    void *f2b4;
    HighOut *f2b8;
    Taps *f2bc;
} SseHandle;

extern const char g_empty[] __attribute__((visibility("hidden")));

unsigned int StarRec_PAL_strlen(const char *s);
int check_pointers(void **p, unsigned short n);
SseFrame *history_frame(SseHandle *h, int k);
void set_error(SseHandle *h, int code);
int frame_step(const short *in, int flag, void *s, Spectrum *t);
int filter_step(const short *in, const short *mic, const Complex **frames, int limiting, int filtering, int other,
                int loudness, void *o, short **out);
int estimate_delay(short **in, short **recv, short **ref, void *o, void *p);
void power_step(void *o, const Complex *src);
int core_step(Complex **spec, Complex **ref, SseFrame *f, void *o, CoreOut *out) __asm__("FUN_0000e514");
int band_monitor(Complex **in, void *s, BandLevels *o);
int suppressor_step(Complex **rows, int track, void *o, BeamOut *s, float mean, float excess);
int beam_step(Complex **in, Complex *echo, const void *flags, void *o, float rate, float level, Complex **p);
int call_17b60(Complex *a, void *s, float *c);
int spectrum_levels(const Complex *spectrum, SseFrame *f, void *t, Levels *out);
int suppress_run(int count, Stage *s, void *o, Levels *out);
int mixer_step(Complex **spec, Stage *s, SseFrame *f, void *o, MixOut *out) __asm__("FUN_00016788");
int high_step(Complex *in, Complex *spec, SseFrame *f, Stage *s, void *o, HighOut *out) __asm__("FUN_0001b56c");
void copy_bufs(SseHandle *h, SseFrame *d, Stage *s, Complex *x);
int level_detect(SseFrame *f, void *s, DetectOut *o);
int pitch_step(Complex *spec, SseFrame *f, void *o, PitchOut *out, char a, char b) __asm__("FUN_0002bec8");
int detect_step(SseFrame *f, void *s, DetectOut *o) __asm__("FUN_00029920");

#define ROUND(x) ((x) < 0.0f ? (x) - 0.5f : (x) + 0.5f)

static inline SseFrame *next_frame(SseHandle *h)
{
    SseFrame *f;

    if (h->f214 == -1) {
        h->f214 = 0;
        f = h->f110;
    } else {
        const int n = h->cfg.f1a;

        f = h->f110 + h->f214;
        if (n > 0) {
            const SseFrame *old = f;
            Complex *f0;
            float *f4, *f8, *fc, *f10, *f14, *f18, *f1c;
            void *f20;

            h->f214 = h->f214 + 1;
            if (h->f214 > n)
                h->f214 = 0;
            f = h->f110 + h->f214;
            f0 = f->f0;
            f4 = f->f4[0];
            f8 = f->f4[1];
            fc = f->f4[2];
            f10 = f->f4[3];
            f14 = f->f4[4];
            f18 = f->f18;
            f1c = f->f1c;
            f20 = f->f20;
            *f = *old;
            f->f0 = f0;
            f->f4[0] = f4;
            f->f4[1] = f8;
            f->f4[2] = fc;
            f->f4[3] = f10;
            f->f4[4] = f14;
            f->f18 = f18;
            f->f1c = f1c;
            f->f20 = f20;
        }
    }
    f->f28 = h->f114;
    f->f3c = h->f118;
    if (h->f20c != 0) {
        const SseConfig *c = &h->cfg;

        f->f51 = h->f124 == 2;
        f->f59 = h->f128 == 2;
        if (c->f40 != 2) {
            f->f57 = 0;
            f->f44 = 32000;
            f->f58 = 0;
        }
        f->f50 = c->f84 == 2;
        if (f->f50 == 0)
            f->f2c = 0;
        h->f20c = 0;
    }
    return f;
}

static inline void clear_stages(Stage *s, int n)
{
    int i;

    StarRec_PAL_memset(s, 0, n * sizeof(Stage));
    for (i = 0; i < n; i++) {
        s[i].f20 = 0.0f;
        s[i].f24 = 0.0f;
        s[i].f28 = 0.0f;
        s[i].f2c = 0.0f;
        s[i].f30 = 0.0f;
    }
}

#define RUN_CORE() \
    do { \
        core_step(spec, refSpec, f, h->f28c, h->f290); \
        cnt = cfg->fee; \
        for (i = 0; i < cnt; i++) \
            spec[i] = h->f290->f0[i]; \
        f->f57 = h->f290->f1a; \
        f->f44 = h->f290->f18; \
        f->f58 = h->f290->f1b; \
        f->f30 = h->f290->f10; \
        f->f34 = h->f290->f14; \
        if (cfg->f1a == 0) \
            f->f1c = h->f290->f4; \
        else if (f->f1c != 0) \
            StarRec_PAL_memcpy(f->f1c, h->f290->f4, cfg->fe2 * sizeof(float)); \
    } while (0)

static inline void finish_frame(SseHandle *h, int k)
{
    SseFrame *const f = history_frame(h, k);

    f->f28 = h->f114;
    f->f3c = h->f118;
    h->f114++;
    if (h->f118 != 0)
        h->f118--;
    h->f210 = 1;
}

int process_input(SseHandle *h, int k, short **in0, short **in1, short **opt)
{
    int ret = 0x101;
    int on0;
    int on1;
    int track;
    int cnt;
    SseConfig *cfg = 0;
    Stage *s;
    Complex *spec[4];
    short *mics[4];
    Stage stages[2];
    short *recv[1];
    short *ref[1];
    short *recvOut[1];
    short *pair[2];
    Complex *refSpec[1];
    int i;

    if (h != 0) {
        if (h->magic != 0xe6702f)
            ret = 0x105;
        else {
            cfg = &h->cfg;
            StarRec_PAL_strncpy(h->f134, g_empty, 200);
            ret = check_pointers((void **)in0, cfg->fe);
            if (ret == 0) {
                cnt = cfg->fe;
                for (i = 0; i < cnt; i++)
                    mics[i] = in0[i];
            }
            if (ret == 0 && cfg->fe8 != 0) {
                ret = check_pointers((void **)in1, cfg->fe8);
                if (ret == 0) {
                    cnt = cfg->fe8;
                    for (i = 0; i < cnt; i++)
                        recv[i] = in1[i];
                }
            }
            if (ret == 0 && cfg->f40 == 2) {
                if (opt != 0) {
                    ret = check_pointers((void **)opt, cfg->fe4);
                    if (ret == 0) {
                        cnt = cfg->fe4;
                        for (i = 0; i < cnt; i++)
                            ref[i] = opt[i];
                    }
                } else if (in1 == 0)
                    ret = 0x101;
                else {
                    if (cfg->fe4 != cfg->fe8) {
                        ret = 0x401;
                        StarRec_PAL_strncpy(h->f134, "receive channel count does not match reference", 200);
                    }
                    for (i = 0; i < cfg->fe4; i++)
                        ref[i] = 0;
                }
            }
            if (StarRec_PAL_strlen(h->f134) == 0)
                set_error(h, ret);
        }
    }
    if (ret != 0)
        return ret;
    if (h->f2bc != 0 && h->f2bc->f0 != 0)
        h->f2bc->f0->fn(h->f2bc->f0->id, cfg->fe, cfg->f16, 2, mics, h->f2bc->f0->user);
    if (cfg->fe8 != 0 && h->f2bc != 0 && h->f2bc->f4 != 0)
        h->f2bc->f4->fn(h->f2bc->f4->id, cfg->fe8, cfg->f16, 2, recv, h->f2bc->f4->user);
    if (cfg->f20 == 4) {
        finish_frame(h, cfg->f1a);
    } else {
        SseFrame *f = next_frame(h);
        int n;

        clear_stages(stages, cfg->fea);
        s = stages;
        f->f24 = k;
        f->f40 = 0;
        f->f3e = 0;
        for (i = 0; i < cfg->fe; i++) {
            frame_step(mics[i], cfg->f94 == 2, h->f21c[i], h->f224[i]);
            spec[i] = h->f224[i]->f0;
            if (h->f224[i]->f8 > f->f3e)
                f->f3e = h->f224[i]->f8;
            if (h->f224[i]->f4 > f->f40)
                f->f40 = h->f224[i]->f4;
            f->f5a[i] = h->f224[i]->fc;
        }
        if (cfg->fe8 != 0) {
            const Complex **frames = 0;

            if (cfg->f24 == 2)
                frames = (const Complex **)h->f290->fc[0];
            for (i = 0; i < cfg->fe8; i++) {
                filter_step(recv[i], mics[i], frames, cfg->f24 == 2, cfg->f28 == 2, cfg->f2c == 2, cfg->f30 == 2,
                            h->f29c[i], h->f2a0[i]);
                recvOut[i] = *h->f2a0[i];
            }
        }
        if (cfg->fb4 == 2)
            estimate_delay(mics, recv, ref, h->f2ac, h->f2b0);
        if ((cfg->f40 == 2) & (opt == 0))
            for (i = 0; i < cfg->fe4; i++)
                ref[i] = recvOut[i];
        if (cfg->fe4 != 0 && cfg->f40 == 2) {
            pair[0] = mics[0];
            pair[1] = ref[0];
            if (h->f2bc != 0 && h->f2bc->f8 != 0)
                h->f2bc->f8->fn(h->f2bc->f8->id, cfg->fe4, cfg->f16, 2, ref, h->f2bc->f8->user);
            if (h->f2bc != 0 && h->f2bc->f14 != 0)
                h->f2bc->f14->fn(h->f2bc->f14->id, 2, cfg->f16, 2, pair, h->f2bc->f14->user);
        }
        if (cfg->f40 == 2) {
            int b;

            for (b = 0; b < cfg->ff4; b++) {
                for (i = 0; i < cfg->fe4; i++) {
                    frame_step(ref[i] + b * cfg->ff6, 0, h->f220[i], h->f228[i]);
                    refSpec[i] = h->f228[i]->f0;
                    f->f5e[i] = h->f228[i]->fc;
                }
                if (b < cfg->ff4 - 1)
                    power_step(h->f28c, refSpec[0]);
            }
        }
        if (cfg->f40 == 2 && cfg->f44 == 1)
            RUN_CORE();
        on0 = cfg->f50 == 2;
        on1 = cfg->f64 == 2;
        track = 0;
        if (cfg->f88 != 1 && cfg->f8c != 1)
            track = 1;
        if ((on0 || on1) && cfg->ff8 != 0) {
            band_monitor(spec, h->f254, h->f258);
            stages[0].f20 = h->f258->fc;
            stages[1].f20 = h->f258->f10;
            stages[0].f24 = h->f258->f14;
            stages[1].f24 = h->f258->f18;
            stages[0].f18 = h->f258->f4;
            stages[1].f18 = h->f258->f8;
        }
        if (on0) {
            suppressor_step(spec, track, h->f25c, h->f260, stages[0].f20, stages[0].f24);
            stages[0].f2c = h->f260->f14;
            stages[0].f30 = h->f260->fc;
            if (f->f51 != 0)
                stages[0].f28 = h->f260->f18;
            if (cfg->ff8 == 0)
                stages[0].f18 = h->f260->f1c;
        }
        if (on1) {
            Stage *const t = &stages[1];

            suppressor_step(spec, track, h->f264, h->f268, t->f20, t->f24);
            t->f2c = h->f268->f14;
            t->f30 = h->f268->fc;
            if (f->f51 != 0)
                t->f28 = h->f268->f18;
            if (cfg->ff8 == 0)
                t->f18 = h->f268->f1c;
        }
        n = 0;
        if (on0)
            spec[n++] = h->f260->f8;
        if (on1)
            spec[n] = h->f268->f8;
        if (cfg->f40 == 2 && cfg->f44 == 2)
            RUN_CORE();
        if (on0 && cfg->ffc != 0)
            beam_step(h->f260->f4, spec[0], stages[0].f18, h->f26c, stages[0].f28, stages[0].f2c, h->f270);
        if (on1 && cfg->f100 != 0) {
            Stage *const t = &stages[1];

            if (on0)
                spec[0] = spec[1];
            beam_step(h->f268->f4, spec[0], t->f18, h->f274, t->f28, t->f2c, h->f278);
        }
        n = 0;
        if (on0) {
            if (cfg->ffc != 0)
                spec[0] = *h->f270;
            n = 1;
        }
        if (on1 && cfg->f100 != 0)
            spec[n] = *h->f278;
        if (cfg->f88 == 2 && cfg->f8c != 1) {
            n = 0;
            if (on0) {
                call_17b60(spec[0], h->f25c, h->f238[0]->f4);
                n = 1;
            }
            if (on1)
                call_17b60(spec[n], h->f264, h->f238[n]->f4);
        }
        for (i = 0; i < cfg->fec; i++) {
            Stage *const t = &stages[i];

            spectrum_levels(spec[i], f, h->f23c[i], h->f240[i]);
            t->fc = h->f240[i]->f4;
            t->f10 = h->f240[i]->f0;
            t->f14 = h->f240[i]->f8;
            suppress_run(h->f114, t, h->f234[i], h->f238[i]);
            t->f0 = h->f238[i]->f4;
            t->f4 = h->f238[i]->f8;
            t->f8 = h->f238[i]->f0;
            t->f1c = h->f238[i]->fc;
        }
        if (cfg->f78 == 2) {
            mixer_step(spec, stages, f, h->f27c, h->f280);
            spec[0] = h->f280->f8;
            s->f0 = h->f280->f1c;
            s->f4 = h->f280->f18;
            s->f8 = h->f280->f20;
            s->fc = h->f280->f10;
            s->f10 = h->f280->fc;
            s->f14 = h->f280->f14;
            s->f1c = h->f280;
            s->f30 = h->f280->f24;
        }
        if (cfg->fa8 == 2) {
            high_step(h->f224[0]->f0, spec[0], f, s, h->f2b4, h->f2b8);
            spec[0] = h->f2b8->f0;
            s->fc = h->f2b8->f4;
            s->f10 = h->f2b8->f8;
            s->f14 = h->f2b8->fc;
            s->f1c = h->f2b8->f10;
        }
        copy_bufs(h, f, s, spec[0]);
        if (h->f114 == 0 && cfg->f1a != 0) {
            for (i = 1; i <= cfg->f1a; i++)
                copy_bufs(h, history_frame(h, i), s, spec[0]);
            if (cfg->f40 == 2 && f->f1c != 0) {
                const unsigned size = cfg->fe2 * sizeof(float);

                for (i = 1; i <= cfg->f1a; i++)
                    StarRec_PAL_memcpy(history_frame(h, i)->f1c, f->f1c, size);
            }
        }
        level_detect(f, h->f244, h->f248);
        f->f48 = ROUND(h->f248->f8);
        f->f4a = ROUND(h->f248->f4);
        f->f55 = h->f248->f15;
        if (f->f50 != 0) {
            pitch_step(spec[0], f, h->f298, h->f294, h->f248->f17, h->f248->f18);
            f->f42 = h->f294->f10;
            f->f53 = h->f294->f18;
            f->f46 = h->f294->fc;
            f->f54 = h->f294->f14;
            f->f2c = h->f294->f0;
        }
        detect_step(f, h->f244, h->f248);
        f->f4c = h->f248->fc;
        f->f52 = h->f248->f16;
        f->f53 = h->f248->f14;
        f->f46 = h->f248->f10;
        f->f42 = h->f248->f12;
        f->f54 = h->f248->f19;
        for (i = 0; i < cfg->fe8; i++)
            h->f2a4[i] = recvOut[i];
        if (cfg->f20 == 5 || cfg->f20 == 6) {
            const int size = cfg->fda * sizeof(short);

            if (cfg->fdc > 1) {
                int j = 0;

                for (i = 0; i < cfg->fda; i++) {
                    h->f230[0][i] = mics[0][j];
                    j += cfg->fdc;
                }
            } else
                StarRec_PAL_memcpy(h->f230[0], mics[0], size);
            for (i = 0; i < cfg->fe8; i++)
                StarRec_PAL_memcpy(h->f2a4[i], recv[i], size);
        }
        finish_frame(h, cfg->f1a);
    }
    return 0;
}
