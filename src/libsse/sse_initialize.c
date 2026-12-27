#include "sse.h"
#include "config.h"

typedef struct {
    int f0;
    int f4;
    int f8;
    void *f12;
} NoiseLevels;

typedef struct {
    char pad0[24];
    int f24;
    int f28;
} AnalysisConfig;

typedef struct {
    char pad0[36];
    int f36;
    char pad40[16];
    void *f56;
} SynthesisConfig;

typedef struct {
    char pad0[12];
    void *f12;
    char pad16[76];
} SpectrumConfig;

typedef struct {
    char pad0[96];
    void *table;
} GainsConfig;

typedef struct {
    char pad0[24];
    short h24;
    char pad26[158];
} CoreConfig;

typedef struct {
    char pad0[28];
    int f28;
    char pad32[120];
} FixedConfig;

typedef struct {
    char pad0[12];
    int f12;
    char pad16[52];
    int f68;
} MixerConfig;

typedef struct {
    char pad0[36];
    int f36;
    char pad40[56];
} ReceiveConfig;

typedef struct {
    char pad0[72];
    int f72;
} HfeConfig;

typedef struct {
    AnalysisConfig mic;
    AnalysisConfig ref;
    SynthesisConfig synthesis;
    char power[12];
    SpectrumConfig spectrum;
    char noise[96];
    GainsConfig gains;
    CoreConfig core;
    char joint[24];
    FixedConfig fixed0;
    FixedConfig fixed1;
    char beam0[72];
    char beam1[72];
    MixerConfig mixer;
    char pitch[64];
    char window[32];
    char table[44];
    ReceiveConfig receive;
    HfeConfig hfe;
} Tuning;

typedef struct {
    int magic;
    Config cfg;
    void *rows;
    char pad276[4];
    short f280;
    short f282;
    unsigned short version;
    int f288;
    char pad292[16];
    char msg[200];
    char pad508[12];
    int ready;
    char pad524[12];
    SseMem *mem;
    void **mic;
    void **ref;
    void **micOut;
    void **refOut;
    void *synthesis;
    void *synthesisOut;
    void **noise;
    NoiseLevels **noiseOut;
    void **power;
    void **powerOut;
    void *spectrum;
    void *spectrumOut;
    char *scratch;
    int scratchSize;
    void *joint;
    void *jointOut;
    void *fixed0;
    void *fixed0Out;
    void *fixed1;
    void *fixed1Out;
    void *beam0;
    void *beam0Out;
    void *beam1;
    void *beam1Out;
    void *mixer;
    void *mixerOut;
    void *gains;
    void *gainsOut;
    void *core;
    void *coreOut;
    void *pitchOut;
    void *pitch;
    void **receive;
    void ***receiveOut;
    void **pcm;
    void **resamplers;
    void *diag;
    void *diagOut;
    void *hfe;
    void *hfeOut;
    char pad700[12];
    void *params;
    void *paramNames;
} Handle;

typedef struct {
    short n;
    void *bsd;
    void *more[2];
    void *size;
    void *moreSize[2];
} Buffers;

typedef struct {
    Buffers *bufs;
    char *scratch;
    int scratchSize;
} RowConfig;

typedef struct {
    int f0;
    int f4;
    short h8;
    short h10;
    int f12;
} RatioIn;

unsigned StarRec_PAL_strlen(const char *s);
extern const char g_empty[] __attribute__((visibility("hidden")));

extern const Filter g_synth_hf __asm__("d_0003a59c");
extern const Filter g_synth_vr __asm__("d_00039964");
extern const Filter g_echo_vr512 __asm__("d_00035c0c");
extern const Filter g_synth_vr512 __asm__("d_00034fd4");
extern const Filter g_echo_hf512 __asm__("d_0003809c");
extern const Filter g_synth_hf512 __asm__("d_00037c64");
extern const Filter g_synth_long __asm__("d_000388c8");
extern const Filter g_echo_long512 __asm__("d_00037438");
extern const Filter g_echo_long256 __asm__("d_00038d00");
extern const Filter g_echo_96 __asm__("d_0003912c");
extern int g_in_8000 __asm__("d_00034fb4");
extern int g_in_12000 __asm__("d_00034f74");
extern int g_in_16000 __asm__("d_00034f54");
extern int g_in_22050 __asm__("d_00034f34");
extern int g_in_11025 __asm__("d_00034f94");
extern int g_out_8000 __asm__("d_00034f14");
extern int g_out_11025 __asm__("d_00034ef4");
extern int g_out_12000 __asm__("d_00034ed4");
extern int g_out_16000 __asm__("d_00034eb4");

extern void set_error(Handle *h, int code);
extern int mem_isStatic(SseMem *m);
extern int mem_ptrs(SseMem *m, int n, void ***out);
extern int row_view_new(SseMem *m, RowConfig *q, void **pa, void **pb);
extern int load_main(Config *cfg, char *msg, SseMem *mem, void *src, void *st);
extern int load_params(Config *cfg, Tuning *obj, char *msg, SseMem *mem, void *src, void *st);
extern int check_match(Config *a, Config *b, char *msg);
extern int check_config(Config *c, char *msg);
extern int fft_workspace_size(int n, int *size);
extern int pool_init(int n, void *h, unsigned size, void **out);
extern int export_all(Config *c, Tuning *t);
extern int overlap_new(SseMem *m, AnalysisConfig *c, void **a, void **b);
extern int tracker_new(SseMem *m, void *c, void **a, void **b);
extern int band_tracker_new(SseMem *m, void *c, void **a, NoiseLevels **b);
extern int adapt_new(SseMem *m, SpectrumConfig *c, void **a, void **b);
extern int core_new(SseMem *m, CoreConfig *c, void **a, void **b);
extern int band_monitor_new(SseMem *m, void *c, void **a, void **b);
extern int suppressor_new(SseMem *m, FixedConfig *c, void **a, void **b);
extern int beam_new(SseMem *m, void *c, void **a, void **b);
extern int limits_create(SseMem *m, MixerConfig *c, void **a, void **b);
extern int gains_new(SseMem *m, GainsConfig *c, void **a, void **b);
extern int filter_new(SseMem *m, ReceiveConfig *c, void **a, void ***b);
extern int resampler_ratio(SseMem *m, RatioIn *in, void **pp, int *out, short *up, short *down);
extern int ramps_new(SseMem *m, SynthesisConfig *c, void **a, void **b);
extern int noise_new(SseMem *m, void *c, void **a, void **b);
extern int bufs_new(SseMem *m, Config *c, void **a, void **b);
extern int band_filter_new(SseMem *m, HfeConfig *c, void **a, void **b);
extern int alloc_io(Handle *h, void *o);
extern int alloc_rows(Handle *h);

#define MERGE(field) \
    if (src->f12 != 0) { \
        if (src->field != 0) \
            dst->field = src->field; \
    } else if (dst->field == 0) \
        dst->field = src->field

#define COPY(field) \
    if (src->field != 0) \
        dst->field = src->field

#define DEFAULT(field, value) \
    if (c->field == 0) \
        c->field = value

static __inline__ void merge_config(Config *src, Config *dst)
{
    MERGE(mics);
    MERGE(recvMask);
    MERGE(rate);
    MERGE(shift);
    MERGE(highBand);
    MERGE(mode);
    MERGE(recvLimiter);
    MERGE(recvFilter);
    MERGE(recvAgc);
    MERGE(recvBwe);
    MERGE(recvEq);
    MERGE(recvEqMode);
    MERGE(nr);
    MERGE(lec);
    MERGE(aec);
    MERGE(aecPos);
    MERGE(res);
    MERGE(lec);
    MERGE(bf0);
    MERGE(bf0Mode);
    MERGE(cal0);
    MERGE(cal0Mode);
    MERGE(bf0Mask);
    MERGE(bf1);
    MERGE(bf1Mode);
    MERGE(cal1);
    MERGE(cal1Mode);
    MERGE(bf1Mask);
    MERGE(mixer);
    MERGE(mixFilter);
    MERGE(mixerMode);
    MERGE(pitch);
    MERGE(wind);
    MERGE(windMode);
    MERGE(agc);
    MERGE(inFilter);
    MERGE(outFilter);
    MERGE(limiterMode);
    MERGE(micNorm);
    MERGE(hfe);
    MERGE(hfeMode);
    MERGE(diag);
    MERGE(micFilter);
    MERGE(refFilter);
    MERGE(synthFilter);
    MERGE(inFilterData);
    MERGE(outFilterData);
}

static __inline__ void copy_config(Config *src, Config *dst)
{
    COPY(mics);
    COPY(recvMask);
    COPY(rate);
    COPY(shift);
    COPY(highBand);
    COPY(mode);
    COPY(recvLimiter);
    COPY(recvFilter);
    COPY(recvAgc);
    COPY(recvBwe);
    COPY(recvEq);
    COPY(recvEqMode);
    COPY(nr);
    COPY(aec);
    COPY(aecPos);
    COPY(res);
    COPY(lec);
    COPY(bf0);
    COPY(bf0Mode);
    COPY(cal0);
    COPY(cal0Mode);
    COPY(bf0Mask);
    COPY(bf1);
    COPY(bf1Mode);
    COPY(cal1);
    COPY(cal1Mode);
    COPY(bf1Mask);
    COPY(mixer);
    COPY(mixFilter);
    COPY(mixerMode);
    COPY(pitch);
    COPY(wind);
    COPY(windMode);
    COPY(agc);
    COPY(inFilter);
    COPY(outFilter);
    COPY(limiterMode);
    COPY(micNorm);
    COPY(hfe);
    COPY(hfeMode);
    COPY(diag);
    COPY(micFilter);
    COPY(refFilter);
    COPY(synthFilter);
    COPY(inFilterData);
    COPY(outFilterData);
}

static __inline__ int default_mask(int channels)
{
    int mask = 0;

    switch (channels) {
    case 4:
        mask |= 16;
    case 3:
        mask |= 8;
    case 2:
        mask |= 4;
    default:
        mask |= 2;
    }
    return mask;
}

static __inline__ int set_defaults(Config *c)
{
    int ret;
    unsigned short length = 64;
    unsigned short band = 0;
    unsigned short first = 0;
    const Filter *mic = &g_synth_hf;
    const Filter *synth = &g_synth_hf;
    const Filter *ref = &g_synth_hf;
    int pitch = 1;

    DEFAULT(mode, 1);
    if (c->mode == 2) {
        length = 118;
        band = 128;
        first = 1;
        mic = synth = ref = &g_synth_vr;
        pitch = 2;
    }
    DEFAULT(rate, 11025);
    if (c->rate == 22050)
        c->outRate = 11025;
    else if (c->rate == 16000 && c->mode != 2)
        c->outRate = 8000;
    else
        c->outRate = c->rate;
    c->reduced = c->rate / c->outRate;
    length *= c->reduced;
    DEFAULT(shift, length);
    c->outShift = c->shift / c->reduced;
    DEFAULT(refRate, c->rate);
    DEFAULT(recvRate, c->rate);
    c->refShift = (unsigned)(c->shift * c->refRate) / c->rate;
    c->recvShift = (unsigned)(c->shift * c->recvRate) / c->rate;
    DEFAULT(hfe, 1);
    DEFAULT(hfeMode, 1);
    c->fft = 256;
    if (c->reduced > 1)
        c->fft = 512;
    c->bins = c->fft / 2 + 1;
    if (c->mode == 2) {
        if (c->fft == 512) {
            mic = ref = &g_echo_vr512;
            synth = &g_synth_vr512;
        }
    } else if (c->fft == 512) {
        mic = ref = &g_echo_hf512;
        synth = &g_synth_hf512;
        if (c->shift > 192) {
            synth = &g_synth_long;
            mic = ref = &g_echo_long512;
        }
    } else {
        if (c->shift > 96) {
            synth = &g_synth_long;
            mic = ref = &g_echo_long256;
        }
        if (c->shift >= 92 && c->shift <= 96)
            ref = synth = mic = &g_echo_96;
    }
    DEFAULT(synthFilter, (Filter *)synth);
    DEFAULT(micFilter, (Filter *)mic);
    DEFAULT(refFilter, (Filter *)ref);
    if (c->synthFilter == 0 || c->micFilter == 0 || c->refFilter == 0)
        ret = 0x116;
    else {
        c->filterLen = c->micFilter->len;
        c->f244 = 1;
        if (c->mode == 1) {
            if (c->fft == 256 && c->filterLen < 512) {
                if (c->shift > 96)
                    c->f244 = 2;
            } else if (c->fft == 512 && c->filterLen < 1024 && c->shift > 192)
                c->f244 = 2;
        }
        c->f246 = c->shift / c->f244;
        if (c->f28 == 0) {
            c->f26 = first;
            c->f28 = first + 1;
        } else
            c->f26 = c->f28 - 1;
        if (c->highBand == 0) {
            unsigned freq = 0;

            if ((unsigned short)c->f2 != 0)
                freq = (unsigned short)c->f2;
            else if (band == 0)
                freq = 4000;
            if (freq != 0) {
                unsigned bin = (freq * c->fft + c->rate / 2) / c->rate;

                band = bin < 1 ? 1 : bin > c->fft / 2 ? c->fft / 2 : bin;
            }
            c->highBand = band;
        }
        DEFAULT(mics, 1);
        if (c->recvCount != 0 && c->recvMask == 0)
            switch (c->recvCount) {
            case 4:
                c->recvMask |= 16;
            case 3:
                c->recvMask |= 8;
            case 2:
                c->recvMask |= 4;
            default:
                c->recvMask |= 2;
            }
        DEFAULT(recvMask, 1);
        DEFAULT(recvLimiter, 1);
        DEFAULT(recvFilter, 1);
        DEFAULT(recvAgc, 1);
        DEFAULT(recvBwe, 1);
        DEFAULT(recvEq, 1);
        DEFAULT(recvEqMode, 1);
        DEFAULT(nr, 1);
        DEFAULT(aec, 1);
        DEFAULT(aecPos, 1);
        DEFAULT(res, 1);
        DEFAULT(lec, 1);
        DEFAULT(bf0, 1);
        DEFAULT(bf0Mode, 1);
        DEFAULT(cal0, 1);
        DEFAULT(cal0Mode, 2);
        if (c->bf0Mask == 0)
            switch (c->mics) {
            case 4:
                c->bf0Mask |= 16;
            case 3:
                c->bf0Mask |= 8;
            case 2:
                c->bf0Mask |= 4;
            default:
                c->bf0Mask |= 2;
            }
        DEFAULT(bf1, 1);
        DEFAULT(bf1Mode, 1);
        DEFAULT(cal1, 1);
        DEFAULT(cal1Mode, 2);
        if (c->bf1Mask == 0)
            switch (c->mics) {
            case 4:
                c->bf1Mask |= 16;
            case 3:
                c->bf1Mask |= 8;
            case 2:
                c->bf1Mask |= 4;
            default:
                c->bf1Mask |= 2;
            }
        DEFAULT(mixer, 1);
        DEFAULT(mixFilter, 1);
        DEFAULT(mixerMode, pitch);
        DEFAULT(pitch, 1);
        DEFAULT(wind, 1);
        DEFAULT(windMode, 1);
        DEFAULT(agc, 1);
        DEFAULT(inFilter, 1);
        DEFAULT(outFilter, 1);
        DEFAULT(limiterMode, 1);
        DEFAULT(micNorm, 1);
        DEFAULT(f156, 1);
        DEFAULT(diag, 1);
        if (c->inFilterData == 0)
            switch (c->rate) {
            case 8000:
                c->inFilterData = &g_in_8000;
                break;
            case 12000:
                c->inFilterData = &g_in_12000;
                break;
            case 16000:
                c->inFilterData = &g_in_16000;
                break;
            case 22050:
                c->inFilterData = &g_in_22050;
                break;
            default:
                c->inFilterData = &g_in_11025;
            }
        if (c->outFilterData == 0)
            switch (c->outRate) {
            case 8000:
                c->outFilterData = &g_out_8000;
                break;
            case 11025:
                c->outFilterData = &g_out_11025;
                break;
            case 12000:
                c->outFilterData = &g_out_12000;
                break;
            case 16000:
                c->outFilterData = &g_out_16000;
                break;
            default:
                c->outFilterData = &g_out_11025;
            }
        ret = 0;
    }
    return ret;
}

static __inline__ int derive_config(Config *c, char *msg)
{
    int ret = 0;

    if (c->aec != 1)
        c->refs = 1;
    else
        c->refs = 0;
    if (c->recvMask != 1)
        c->recvCount = 1;
    else
        c->recvCount = 0;
    c->analyses = 1;
    c->outputs = 1;
    if (c->bf0 != 1 && c->bf1 != 1)
        c->analyses = 2;
    else if (c->mics == 2 && c->bf0 == 1 && c->bf1 == 1)
        c->analyses = 2;
    if (c->mode == 4)
        c->outputs = c->mics;
    if (c->mics > 4 || c->recvCount > 1 || c->outputs > 4 || c->refs > 1 || c->analyses > 2) {
        StarRec_PAL_strncpy(msg, "invalid number of input and/or output channels", 200);
        ret = 0x113;
    }
    if (c->aec == 1)
        c->beams = 0;
    else if (c->aecPos == 1)
        c->beams = c->mics;
    else if (c->bf0 == 1) {
        if (c->bf1 == 1)
            c->beams = c->mics;
        else
            c->beams = 1;
    } else if (c->bf1 == 1)
        c->beams = 1;
    else
        c->beams = 2;
    c->gains = 0;
    if (c->res != 1 || c->nr != 1)
        c->gains = 1;
    c->jointBf = 0;
    c->adaptBf0 = 0;
    c->adaptBf1 = 0;
    if ((c->bf0Mode == 5 || c->bf0Mode == 6) && (c->bf1Mode == 5 || c->bf1Mode == 6))
        c->jointBf = 1;
    if (c->bf0Mode == 3 || c->bf0Mode == 4 || c->bf0Mode == 6)
        c->adaptBf0 = 1;
    if (c->bf1Mode == 3 || c->bf1Mode == 4 || c->bf1Mode == 6)
        c->adaptBf1 = 1;
    c->highBins = c->highBand + 1;
    c->binRate = (float)c->rate / c->fft;
    c->frameTime = c->shift * 1000.0f / c->rate;
    c->estimates = c->analyses;
    return ret;
}

static __inline__ __attribute__((always_inline)) int init_modules(Handle *h, Tuning *t)
{
    int ret = 0;
    int i;
    Config *c = &h->cfg;
    SseMem *mem = h->mem;

    if (c->mics != 0) {
        ret = mem_ptrs(mem, c->mics, &h->mic);
        if (ret != 0)
            StarRec_PAL_strncpy(h->msg, "error allocating memory for mic analysis main struct", 200);
        else {
            ret = mem_ptrs(mem, c->mics, &h->micOut);
            if (ret != 0)
                StarRec_PAL_strncpy(h->msg, "error allocating memory for mic analysis result struct", 200);
        }
        for (i = 0; ret == 0 && i < c->mics; i++) {
            ret = overlap_new(mem, &t->mic, &h->mic[i], &h->micOut[i]);
            if (ret != 0)
                StarRec_PAL_strncpy(h->msg, "error initializing mic analysis module", 200);
        }
    }
    if (ret == 0 && c->refs != 0) {
        ret = mem_ptrs(mem, c->refs, &h->ref);
        if (ret != 0)
            StarRec_PAL_strncpy(h->msg, "error allocating memory for ref analysis main struct", 200);
        else {
            ret = mem_ptrs(mem, c->refs, &h->refOut);
            if (ret != 0)
                StarRec_PAL_strncpy(h->msg, "error allocating memory for ref analysis result struct", 200);
        }
        *(short *)((char *)&t->ref + 2) = c->f246;
        for (i = 0; ret == 0 && i < c->refs; i++) {
            ret = overlap_new(mem, &t->ref, &h->ref[i], &h->refOut[i]);
            if (ret != 0)
                StarRec_PAL_strncpy(h->msg, "error initializing ref analysis module", 200);
        }
    }
    if (ret == 0 && c->estimates != 0) {
        ret = mem_ptrs(mem, c->estimates, &h->power);
        if (ret != 0)
            StarRec_PAL_strncpy(h->msg, "error allocating memory for power est. main struct", 200);
        else {
            ret = mem_ptrs(mem, c->estimates, &h->powerOut);
            if (ret != 0)
                StarRec_PAL_strncpy(h->msg, "error allocating memory for power est. result struct", 200);
        }
        for (i = 0; ret == 0 && i < c->estimates; i++) {
            ret = tracker_new(mem, t->power, &h->power[i], &h->powerOut[i]);
            if (ret != 0)
                StarRec_PAL_strncpy(h->msg, "error initializing power estimation module", 200);
        }
    }
    if (ret == 0 && c->estimates != 0) {
        ret = mem_ptrs(mem, c->estimates, &h->noise);
        if (ret != 0)
            StarRec_PAL_strncpy(h->msg, "error allocating memory for noise est. main struct", 200);
        else {
            ret = mem_ptrs(mem, c->estimates, (void ***)&h->noiseOut);
            if (ret != 0)
                StarRec_PAL_strncpy(h->msg, "error allocating memory for noise est. result struct", 200);
        }
        for (i = 0; ret == 0 && i < c->estimates; i++) {
            ret = band_tracker_new(mem, t->noise, &h->noise[i], &h->noiseOut[i]);
            if (ret != 0)
                StarRec_PAL_strncpy(h->msg, "error initializing noise estimation module", 200);
        }
    }
    if (ret == 0) {
        t->spectrum.f12 = h->noiseOut[0]->f12;
        ret = adapt_new(mem, &t->spectrum, &h->spectrum, &h->spectrumOut);
        if (ret != 0)
            StarRec_PAL_strncpy(h->msg, "error initializing spectrum information module", 200);
    }
    if (ret == 0 && c->aec != 1) {
        ret = core_new(mem, &t->core, &h->core, &h->coreOut);
        if (ret != 0)
            StarRec_PAL_strncpy(h->msg, "error initializing acoustic echo cancellation module", 200);
    }
    if (ret == 0 && (c->bf0 != 1 || c->bf1 != 1) && c->jointBf != 0) {
        ret = band_monitor_new(mem, t->joint, &h->joint, &h->jointOut);
        if (ret != 0)
            StarRec_PAL_strncpy(h->msg, "error initializing joint BF module", 200);
    }
    if (ret == 0 && c->bf0 != 1) {
        if (c->mixer != 1)
            t->fixed0.f28 = t->mixer.f12;
        ret = suppressor_new(mem, &t->fixed0, &h->fixed0, &h->fixed0Out);
        if (ret != 0)
            StarRec_PAL_strncpy(h->msg, "error initializing fixed BF module", 200);
        if (ret == 0 && c->adaptBf0 != 0) {
            ret = beam_new(mem, t->beam0, &h->beam0, &h->beam0Out);
            if (ret != 0)
                StarRec_PAL_strncpy(h->msg, "error initializing adaptive BF module", 200);
        }
    }
    if (ret == 0 && c->bf1 != 1) {
        if (c->mixer != 1)
            t->fixed1.f28 = t->mixer.f12;
        ret = suppressor_new(mem, &t->fixed1, &h->fixed1, &h->fixed1Out);
        if (ret != 0)
            StarRec_PAL_strncpy(h->msg, "error initializing fixed BF module", 200);
        if (ret == 0 && c->adaptBf1 != 0) {
            ret = beam_new(mem, t->beam1, &h->beam1, &h->beam1Out);
            if (ret != 0)
                StarRec_PAL_strncpy(h->msg, "error initializing adaptive BF module", 200);
        }
    }
    if (ret == 0 && c->mixer != 1) {
        t->mixer.f68 = *(int *)h->noiseOut[0]->f12;
        ret = limits_create(mem, &t->mixer, &h->mixer, &h->mixerOut);
        if (ret != 0)
            StarRec_PAL_strncpy(h->msg, "error initializing mixer module", 200);
    }
    if (ret == 0 && c->gains != 0) {
        t->gains.table = c->wind == 1 || c->windMode == 2 ? 0 : t->table;
        ret = gains_new(mem, &t->gains, &h->gains, &h->gainsOut);
        if (ret != 0)
            StarRec_PAL_strncpy(h->msg, "error initializing NR/RAE module", 200);
    }
    if (ret == 0 && c->recvCount != 0) {
        ret = mem_ptrs(mem, c->recvCount, &h->receive);
        if (ret != 0)
            StarRec_PAL_strncpy(h->msg, "error allocating memory for receive main struct", 200);
        else {
            ret = mem_ptrs(mem, c->recvCount, (void ***)&h->receiveOut);
            if (ret != 0)
                StarRec_PAL_strncpy(h->msg, "error allocating memory for receive result struct", 200);
        }
        if (c->aec != 1)
            t->receive.f36 = (t->core.h24 * c->rate * c->f244 / c->shift + 500) / 1000 + 1;
        for (i = 0; ret == 0 && i < c->recvCount; i++) {
            ret = filter_new(mem, &t->receive, &h->receive[i], &h->receiveOut[i]);
            if (ret != 0)
                StarRec_PAL_strncpy(h->msg, "error initializing receive module", 200);
        }
    }
    if (ret == 0 && c->recvCount != 0) {
        ret = mem_ptrs(mem, c->recvCount, &h->pcm);
        if (ret != 0)
            StarRec_PAL_strncpy(h->msg, "error allocating memory for receive pcm array", 200);
        for (i = 0; ret == 0 && i < c->recvCount; i++)
            h->pcm[i] = *h->receiveOut[i];
        if (c->reduced > 1) {
            short down;
            RatioIn in;

            in.f0 = c->rate;
            in.f12 = 0;
            in.f4 = c->outRate;
            in.h8 = c->shift;
            in.h10 = 0;
            ret = mem_ptrs(mem, c->recvCount, &h->resamplers);
            if (ret != 0)
                StarRec_PAL_strncpy(h->msg, "error allocating memory for receive resample array", 200);
            for (i = 0; ret == 0 && i < c->recvCount; i++) {
                ret = resampler_ratio(mem, &in, &h->resamplers[i], 0, 0, &down);
                if (ret != 0)
                    StarRec_PAL_strncpy(h->msg, "error initializing receive resampler", 200);
            }
        }
    }
    if (ret == 0) {
        t->synthesis.f56 = c->agc == 1 ? 0 : t->window;
        ret = ramps_new(mem, &t->synthesis, &h->synthesis, &h->synthesisOut);
        if (ret != 0)
            StarRec_PAL_strncpy(h->msg, "error initializing synthesis module", 200);
    }
    if (ret == 0 && c->pitch != 1) {
        ret = noise_new(mem, t->pitch, &h->pitch, &h->pitchOut);
        if (ret != 0)
            StarRec_PAL_strncpy(h->msg, "error initializing pitch est. module", 200);
    }
    if (ret == 0 && c->diag != 1) {
        ret = bufs_new(mem, c, &h->diag, &h->diagOut);
        if (ret != 0)
            StarRec_PAL_strncpy(h->msg, "error initializing diagnostic module", 200);
    }
    if (ret == 0 && c->hfe != 1) {
        t->hfe.f72 = *(int *)h->noiseOut[0]->f12;
        ret = band_filter_new(mem, &t->hfe, &h->hfe, &h->hfeOut);
        if (ret != 0)
            StarRec_PAL_strncpy(h->msg, "error initializing frequency-domain hfe module", 200);
    }
    if (ret == 0) {
        int q;

        h->f282 = c->filterLen - c->shift;
        if (c->limiterMode == 2)
            h->f282 += t->synthesis.f36 * c->outRate / 1000 - 1;
        h->f282 += c->f26 * c->shift;
        i = h->f282;
        q = i / c->shift;
        h->f282 = q;
        if (i != q * c->shift)
            h->f282 = q + 1;
        h->f280 = h->f282;
    }
    return ret;
}

int sseInitialize(Buffers *bufs, Handle *h, void **out, char *errbuf)
{
    Config *c = 0;
    SseMem *mem = 0;
    int ret = 0;
    int restored = 0;
    Tuning t;
    Config loaded;

    StarRec_PAL_memset(&loaded, 0, sizeof loaded);
    if (h == 0)
        ret = 0x101;
    else if (h->magic == 0xe6702f) {
        ret = 0x104;
        set_error(h, ret);
    } else if (h->magic != 0xa96709)
        ret = 0x103;
    else if (out != 0 && *out != 0)
        ret = 0x105;
    else {
        StarRec_PAL_strncpy(h->msg, g_empty, 200);
        c = &h->cfg;
        mem = h->mem;
        if (bufs != 0 && bufs->n != 0) {
            if (mem_isStatic(mem) != 0) {
                StarRec_PAL_strncpy(h->msg, "BSD cannot currently be used with external memory", 200);
                ret = 0x10d;
            } else {
                RowConfig src;

                src.bufs = bufs;
                src.scratch = h->scratch;
                src.scratchSize = h->scratchSize;
                ret = row_view_new(mem, &src, &h->params, &h->paramNames);
                if (ret != 0)
                    StarRec_PAL_strncpy(h->msg, "error initializing BSD module", 200);
                if (ret == 0) {
                    ret = load_main(&loaded, h->msg, mem, h->params, h->paramNames);
                    if (ret == 0)
                        ret = check_match(&loaded, c, h->msg);
                    if (ret == 0) {
                        if (h->ready != 0)
                            merge_config(&loaded, c);
                        else
                            copy_config(&loaded, c);
                    }
                }
            }
        }
    }
    if (ret == 0) {
        if (c->mode == 5) {
            restored = 1;
            c->mode = 1;
        } else if (c->mode == 6) {
            restored = 1;
            c->mode = 2;
        }
        ret = set_defaults(c);
        if (ret == 0)
            ret = check_config(c, h->msg);
        if (ret == 0)
            ret = derive_config(c, h->msg);
        if (ret == 0) {
            int size = 0;
            int err;

            err = fft_workspace_size(c->fft, &size);
            if (err == 0) {
                void *work = 0;

                ret = mem_bytes(mem, size, &work);
                if (ret == 0)
                    err = pool_init(c->fft, work, size, &c->pool);
            }
            if (err != 0) {
                StarRec_PAL_strncpy(h->msg, "error initializing FFT module", 200);
                switch (err) {
                case 1:
                    ret = 0x100;
                    break;
                case 2:
                    ret = 0x101;
                    break;
                default:
                    ret = 0x114;
                }
            }
        }
        if (ret == 0) {
            ret = export_all(c, &t);
            t.ref.f28 = c->f8;
            t.ref.f24 = c->f4;
            if ((unsigned short)c->f0 != 0)
                t.core.h24 = ((unsigned short)c->f0 - 1) * c->frameTime / c->f244;
            if (ret == 0 && h->params != 0)
                ret = load_params(c, &t, h->msg, mem, h->params, h->paramNames);
            if (ret == 0)
                ret = init_modules(h, &t);
            c->f2 = c->highBand * c->binRate;
            c->f8 = t.ref.f28;
            c->f4 = t.ref.f24;
            if (c->aec != 1)
                c->f0 = (t.core.h24 * c->rate * c->f244 / c->shift + 500) / 1000 + 1;
            if (ret == 0 && out != 0) {
                ret = mem_bytes(mem, 20, out);
                if (ret == 0)
                    ret = alloc_io(h, *out);
                else
                    StarRec_PAL_strncpy(h->msg, "error allocating memory for result structure", 200);
            }
        }
    }
    if (ret == 0 && h != 0) {
        ret = alloc_rows(h);
        if (ret != 0)
            StarRec_PAL_strncpy(h->msg, "error initializing state ring buffer", 200);
    }
    if (ret == 0) {
        h->magic = 0xe6702f;
        if (restored) {
            h->f288 = c->mode;
            if (c->mode == 1)
                c->mode = 5;
            else
                c->mode = 6;
        }
        if (h->version > 2) {
            ret = 1;
            h->version = 2;
        }
    } else if (h != 0)
        h->magic = 0x14fe042;
    if (h != 0 && StarRec_PAL_strlen(h->msg) == 0)
        set_error(h, ret);
    sseGetErrorMessage((SSE *)h, errbuf);
    return ret;
}
