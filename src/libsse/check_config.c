typedef struct {
    int f0;
    float len;
} Filter;

typedef struct {
    char pad0[14];
    unsigned short mics;
    int recvMask;
    unsigned short rate;
    unsigned short shift;
    unsigned short highBand;
    char pad26[6];
    int mode;
    int recvLimiter;
    int recvFilter;
    int recvAgc;
    int recvBwe;
    int recvEq;
    int recvEqMode;
    int nr;
    int aec;
    int aecPos;
    int res;
    int lec;
    int bf0;
    int bf0Mode;
    int cal0;
    int cal0Mode;
    int bf0Mask;
    int bf1;
    int bf1Mode;
    int cal1;
    int cal1Mode;
    int bf1Mask;
    int mixer;
    int mixerMode;
    int mixFilter;
    int pitch;
    int wind;
    int windMode;
    int agc;
    int inFilter;
    int outFilter;
    int f156;
    int limiterMode;
    int micNorm;
    int hfe;
    int hfeMode;
    int f176;
    int diag;
    int f184;
    Filter *micFilter;
    Filter *refFilter;
    char pad196[24];
    unsigned short reduced;
    unsigned short fft;
    char pad224[8];
    unsigned short recvCount;
    char pad234[10];
    unsigned short f244;
    unsigned short f246;
    char pad248[12];
    unsigned short refRate;
    unsigned short recvRate;
} Config;

extern const char g_bad_fft[] __attribute__((visibility("hidden")));

extern char *StarRec_PAL_strncpy(char *d, const char *s, unsigned n);
extern int in_range3(int x);

#define ERR(code, text) \
    do { \
        StarRec_PAL_strncpy(msg, text, 200); \
        ret = code; \
    } while (0)

int check_config(Config *c, char *msg)
{
    int ret = 0;

    if ((int)c->micFilter->len != (int)c->refFilter->len)
        ERR(0x115, "length mismatch between microphone and reference filters");
    if (c->fft > 512)
        ERR(0x114, g_bad_fft);
    if (c->rate * c->highBand / c->fft < 3000 || c->highBand > c->fft / 2)
        ERR(0x10f, "invalid high frequency band");
    if (c->rate != 8000 && c->rate != 11025 && c->rate != 12000 && c->rate != 16000 && c->rate != 22050)
        ERR(0x111, "invalid input speech sample rate");
    if (c->rate != c->refRate && c->rate != c->refRate * 2)
        ERR(0x111, "invalid reference input sample rate");
    if (c->rate != c->recvRate && c->rate != c->recvRate * 2)
        ERR(0x111, "invalid receive input sample rate");
    if (c->hfe != 1 && c->mode == 2 && c->rate != 22050)
        ERR(0x111, "hfe requires 22kHz input for VR mode");
    if (c->shift < 64 || (c->shift & 1) != 0 || (c->reduced > 1 && c->shift < 128))
        ERR(0x112, "invalid FrameShift");
    else if (c->mode == 1) {
        if (c->shift > c->fft)
            ERR(0x112, "invalid FrameShift");
        if (c->f246 * c->f244 != c->shift)
            ERR(0x112, "invalid FrameShift for reduced complexity mode");
    } else if (c->mode == 2) {
        const unsigned rate = c->rate;

        if ((rate == 8000 && c->shift != 80) || (rate == 11025 && (c->shift != 118 && c->shift != 128)) ||
            (rate == 22050 && c->shift != 236) || (rate == 12000 && c->shift != 128) ||
            (rate == 16000 && (c->shift < 166 || c->shift > 174)))
            ERR(0x112, "invalid FrameShift");
    }
    if (c->mics > 4)
        ERR(0x113, "number of microphone input channels too large");
    if (!in_range3(c->nr))
        ERR(0x10f, "invalid noise reduction switch");
    if (!in_range3(c->aec))
        ERR(0x10f, "invalid acoustic echo cancellation switch");
    if (!in_range3(c->res))
        ERR(0x10f, "invalid residual acoustic echo suppression switch");
    if ((c->res == 2 && c->aec != 2) || (c->res != 1 && c->aec == 1))
        ERR(0x10f, "residual acoustic echo suppression requires echo cancellation");
    if (c->aecPos < 1 || c->aecPos > 2)
        ERR(0x10f, "invalid acoustic echo canceller position");
    if (!in_range3(c->recvLimiter))
        ERR(0x10f, "invalid switch for receive-side limiter");
    if (!in_range3(c->recvFilter))
        ERR(0x10f, "invalid switch for receive-side filter");
    if (!in_range3(c->recvAgc))
        ERR(0x10f, "invalid switch for receive-side agc");
    if (!in_range3(c->recvBwe))
        ERR(0x10f, "invalid switch for receive-side bandwidth extension");
    if (c->recvEq < 1 || c->recvEq > 2)
        ERR(0x10f, "invalid switch for receive-side adaptive equalization");
    if (c->recvEqMode < 1 || c->recvEqMode > 2)
        ERR(0x10f, "invalid receive-side adaptive equalization mode");
    if (c->recvAgc != 1)
        ERR(0x118, "receive-side agc not implemented");
    if (c->recvEq != 1)
        ERR(0x118, "receive-side adaptive equalization not implemented");
    if (c->recvMask < 1 || c->recvMask > 2)
        ERR(0x113, "invalid receive input channel mask");
    if (c->recvCount > 1)
        ERR(0x113, "invalid receive input channel count");
    if ((c->recvLimiter != 1 || c->recvFilter != 1 || c->recvAgc != 1 || c->recvBwe != 1 || c->recvEq != 1) &&
        c->recvMask != 2)
        ERR(0x113, "receive processing requires receive input");
    if (((c->recvLimiter != 1 || c->recvAgc != 1 || c->recvEq != 1) && c->aec == 1) ||
        ((c->recvLimiter == 2 || c->recvAgc == 2 || c->recvEq == 2) && c->aec != 2))
        ERR(0x10f, "receive-side agc, limiter, and adaptive equalization require acoustic echo cancellation");
    if (c->lec < 1 || c->lec > 2)
        ERR(0x10f, "invalid line echo cancellation switch");
    if (c->lec != 1)
        ERR(0x118, "line echo cancellation not implemented");
    if ((c->mode < 1 || c->mode > 2) && c->mode != 4)
        ERR(0x10f, "invalid operation mode");
    if (c->bf0 < 1 || c->bf0 > 2)
        ERR(0x10f, "invalid driver beamformer switch");
    if (c->bf0Mode < 1 || c->bf0Mode > 6)
        ERR(0x10f, "invalid driver beamformer mode");
    if (c->cal0 < 1 || c->cal0 > 2)
        ERR(0x10f, "invalid driver self-calibration switch");
    if (c->cal0Mode < 1 || c->cal0Mode > 2)
        ERR(0x10f, "invalid driver self-calibration mode");
    if (c->bf1 < 1 || c->bf1 > 2)
        ERR(0x10f, "invalid co-driver beamformer switch");
    if (c->bf1Mode < 1 || c->bf1Mode > 6)
        ERR(0x10f, "invalid co-driver beamformer mode");
    if (c->cal1 < 1 || c->cal1 > 2)
        ERR(0x10f, "invalid co-driver self-calibration switch");
    if (c->cal1Mode < 1 || c->cal1Mode > 2)
        ERR(0x10f, "invalid co-driver self-calibration mode");
    if (c->bf0Mode == 2 || c->bf1Mode == 2)
        ERR(0x118, "filter and sum beamformer not implemented");
    if ((c->bf0 != 1 || c->bf1 != 1) && c->mics <= 1)
        ERR(0x113, "beamforming requires at least 2 input channels");
    if (c->bf0 != 1 || c->bf1 != 1) {
        const int a = c->bf0Mode >= 5 && c->bf0Mode <= 6;
        const int b = c->bf1Mode >= 5 && c->bf1Mode <= 6;

        if ((a && !b) || (b && !a))
            ERR(0x10f, "Incompatible modes for driver and co-driver beamformer.");
    }
    if (c->bf0 != 1) {
        int mask = c->bf0Mask;

        switch (c->mics) {
        case 4:
            mask &= ~16;
        case 3:
            mask &= ~8;
        case 2:
            mask &= ~4;
        }
        if (mask & ~2)
            ERR(0x113, "invalid driver beam input mask");
    }
    if (c->bf1 != 1) {
        int mask = c->bf1Mask;

        switch (c->mics) {
        case 4:
            mask &= ~16;
        case 3:
            mask &= ~8;
        case 2:
            mask &= ~4;
        }
        if (mask & ~2)
            ERR(0x113, "invalid co-driver beam input mask");
    }
    if (c->mixer < 1 || c->mixer > 2)
        ERR(0x10f, "invalid mixer switch");
    if (c->mixer == 2) {
        if ((c->bf0 != 2 && c->bf1 == 2) || (c->bf0 == 2 && c->bf1 != 2))
            ERR(0x10f, "the mixer requires either none or 2 active beamformers");
        if (c->bf0 != 2 && c->bf1 != 2 && c->mics != 2)
            ERR(0x113, "a mixer working without BF needs exactly 2 microphone signals");
    }
    if (c->mixer == 1 && c->mode != 4) {
        if (c->bf0 == 2 && c->bf1 == 2)
            ERR(0x10f, "both driver and codriver beamforming active requires mixer on");
        if (c->mics > 1 && c->bf0 != 2 && c->bf1 != 2)
            ERR(0x10f, "multi-channel input without beamforming requires mixer on");
    }
    if (c->mixerMode < 1 || c->mixerMode > 3)
        ERR(0x10f, "invalid mixer mode");
    if (!in_range3(c->mixFilter))
        ERR(0x10f, "invalid complex mixer filter switch");
    if (((c->mixFilter != 1 && c->mixer == 1) || (c->mixFilter == 2 && c->mixer != 2)) && c->mixFilter != 1)
        ERR(0x10f, "complex mixer post filter requires mixer");
    if (c->limiterMode < 1 || c->limiterMode > 2)
        ERR(0x10f, "invalid send limiter mode");
    if (!in_range3(c->pitch))
        ERR(0x10f, "invalid pitch estimation switch");
    if (!in_range3(c->wind))
        ERR(0x10f, "invalid windbuffet removal switch");
    if ((c->wind != 1 && c->nr == 1) || (c->wind == 2 && c->nr != 2))
        ERR(0x10f, "windbuffet removal requires noise reduction");
    if (c->windMode < 1 || c->windMode > 3)
        ERR(0x10f, "invalid windbuffet removal mode");
    if (c->bf0 == 1 && c->bf1 == 1 && (c->windMode >= 2 && c->windMode <= 3))
        ERR(0x10f, "multi-channel windbuffet removal requires beamforming on");
    if (!in_range3(c->hfe))
        ERR(0x10f, "invalid hfe switch");
    if (c->hfeMode != 1)
        ERR(0x10f, "invalid high frequency encoding mode");
    if (!in_range3(c->agc))
        ERR(0x10f, "invalid agc switch");
    if (!in_range3(c->inFilter))
        ERR(0x10f, "invalid input filter switch");
    if (!in_range3(c->outFilter))
        ERR(0x10f, "invalid output filter switch");
    if (c->micNorm < 1 || c->micNorm > 2)
        ERR(0x10f, "invalid mic normalization switch");
    if (c->micNorm != 1)
        ERR(0x118, "mic normalization not implemented");
    if (!in_range3(c->diag))
        ERR(0x10f, "invalid diagnostics switch");
    if (c->diag == 2 && c->recvMask == 1)
        ERR(0x113, "diagnostics module requires receive input");
    if (c->mixFilter != 1)
        ERR(0x119, "complex mixer module not integrated");
    return ret;
}
