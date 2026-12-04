/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 */
__asm__(".set _ZTIi, d_082a9f28");

static inline bool NV_FAILED(int r) { return r < 0; }

struct WavDev {
    void *vt;
    int x[7];
    int start(int x) __asm__("FUN_08198700");
    unsigned U32() throw(int) __asm__("FUN_08181440");
    unsigned short U16() throw(int) __asm__("FUN_08181520");
    unsigned char U8() throw(int) __asm__("FUN_08181600");
    void SkipBytes(int n) throw(int) __asm__("FUN_08181b60");
    unsigned long long Pos() throw(int) __asm__("FUN_08198820");
};

struct WavEv {
    int x[5];
};

struct WavFmt {
    int x0;
    int x4;
    unsigned bitrate;
    unsigned channels;
    unsigned bits;
    unsigned rate;
    unsigned off;
    unsigned size;
    union {
        unsigned frame;
    };
    union {
        unsigned bufsize;
    };
};

struct WavQueue {
    int init(unsigned esize) __asm__("FUN_08106b80");
};

struct WavSrc {
    void *vt;
    char pad4[0x84];
    WavDev dev;
    WavEv ev;
    WavFmt fmt;
    char pade4[0x10];
    WavQueue queue;
};

int nv_ev_seek(WavEv *e, unsigned long long pos) __asm__("FUN_0819bca0");

int demux_wav_start(WavSrc *const s, int x) __asm__("FUN_080e4ca0");
int demux_wav_start(WavSrc *const s, int x)
{
    int r = s->dev.start(x);
    if (NV_FAILED(r))
        return r;
    try {
        if (s->dev.U32() != 0x46464952)
            return 0x80000018;
        if (s->dev.U32() <= 31)
            return 0x80000018;
        if (s->dev.U32() != 0x45564157)
            return 0x80000018;
        unsigned id = 0;
        while (id != 0x20746d66) {
            id >>= 8;
            id |= s->dev.U8() << 24;
        }
        if (s->dev.U32() <= 15)
            return 0x80000018;
        if (s->dev.U16() != 1)
            return 0x80000018;
        s->fmt.channels = s->dev.U16();
        s->fmt.rate = s->dev.U32();
        s->fmt.bitrate = s->dev.U32() << 3;
        s->dev.SkipBytes(2);
        s->fmt.bits = s->dev.U16();
        unsigned c = s->fmt.channels;
        s->fmt.frame = c * ((s->fmt.bits + 7) >> 3);
        s->fmt.bufsize = s->fmt.frame << 10;
        id = 0;
        while (id != 0x61746164) {
            id >>= 8;
            id |= s->dev.U8() << 24;
        }
        s->fmt.size = s->dev.U32();
        s->fmt.off = s->dev.Pos();
        r = nv_ev_seek(&s->ev, s->fmt.off);
        if (NV_FAILED(r))
            return r;
    } catch (int e) {
        return e;
    }
    r = s->queue.init(s->fmt.bufsize);
    if (NV_FAILED(r))
        return r;
    return 0;
}
