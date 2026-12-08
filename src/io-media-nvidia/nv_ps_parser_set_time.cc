/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __divdi3_i4=0x08045630 */
static const long long NV_TIME_INVALID = (long long)0x8000000000000000ULL;

struct NvPsVInfo {
    int x0;
    int x4;
    int x8;
    int x12;
    int x16;
};

struct NvPsAInfo {
    int x0;
    int x4;
    float x8;
    float x12;
};

struct NvPsVStream {
    int x0;
    int valid;
    int type;
    NvPsVInfo info;
};

struct NvPsAStream {
    int x0;
    int valid;
    int type;
    int x12;
    int x16;
    float x20;
    float x24;
};

struct NvPsBuf {
    int busy;
    int idx;
    int sub;
    void *stream;
    unsigned char *data;
    unsigned used;
    int x24;
    unsigned char *mem;
    unsigned size;
    long long pts;
    long long dts;
    long long seq;
};

struct NvPsInfo {
    int x0;
    unsigned rate;
};

struct NvPsSink;
struct NvPsSinkVt {
    void *v0[3];
    int (*seek)(NvPsSink *s, void *a, long long pos);
    void *v4[2];
    int (*alloc)(NvPsSink *s, int i, unsigned n, unsigned char **mem, int *x);
    int (*info)(NvPsSink *s, NvPsInfo *i);
    int (*audio)(NvPsSink *s, NvPsAStream *a);
    int (*video)(NvPsSink *s, NvPsVStream *v);
    int (*start)(NvPsSink *s);
    int (*eos)(NvPsSink *s);
    int (*x48)(NvPsSink *s);
    int (*deliver)(NvPsSink *s, NvPsBuf *b);
};
struct NvPsSink {
    NvPsSinkVt *vt;
};

struct NvPsFlags {
    int x0[9];
    int x36;
    char pad40[0x150];
};

struct CNvMpegPsParser;
struct CNvMpegPsParserVt {
    void *v0[6];
    int (*remove_video)(CNvMpegPsParser *p, unsigned i);
    void *v7;
    int (*remove_audio)(CNvMpegPsParser *p, unsigned i);
};

struct CNvMpegPsParser {
    CNvMpegPsParserVt *vt;
    NvPsFlags flags;
    char pad17c[20];
    NvPsSink *sink;
    int x194;
    int state;
    void *cur;
    unsigned char inbuf[0x800];
    unsigned char *cur_data;
    unsigned char *cur_end;
    int cur_off;
    long long seq;
    long long x9b4;
    long long pos;
    long long size;
    long long start;
    long long end;
    long long x9dc;
    long long last;
    long long t0;
    long long p0;
    long long time;
    long long rate;
    int xa0c;
    int xa10;
    int xa14;
    int xa18;
    int vdone;
    int adone;
    int has_video;
    int has_audio;
    NvPsBuf bufs[3];
    NvPsInfo info;
    NvPsVStream vs[8];
    NvPsAStream as[2];

    int SetTime(long long t) __asm__("FUN_08124d60");
};

int CNvMpegPsParser::SetTime(long long t)
{
    if (t == NV_TIME_INVALID) {
        xa18 = 1;
        if (__builtin_expect(state == 5, 1))
            goto ok;
        return 0x80000013;
    }
    time = t;
    if (state == 7 || (state == 8 && x9dc >= t))
        return 0x80000013;
    if (state == 2 && time > 250000) {
        t0 = time;
        p0 = pos;
        if (xa18 || (vdone && adone))
            state = 3;
        else
            state = 6;
        return 0;
    }
    if (time > last && state == 4) {
        register int z __asm__("r5");
        __asm__ ("" : "=r" (z));
        register long long t1 __asm__("r10") = t0;
        last = time;
        if (time > t1 + 200000) {
            register long long ps __asm__("r6") = pos;
            if (ps > p0) {
                long long d = ps - p0;
                long long e = time - t1;
                __asm__ ("" : "+r" (e) : "r" (z));
                if (d <= 0x10c6f7a0b5dLL)
                    rate = d * 8000000 / e;
                else if (time > 8000000)
                    rate = d / (e / 8000000);
                else
                    rate = 0x7fffffffffffffffLL;
            }
        }
        if ((long long)(info.rate + 100000) < rate) {
            rate = info.rate;
            xa0c = 0;
            last = -1;
        }
    }
ok:
    return 0;
}


