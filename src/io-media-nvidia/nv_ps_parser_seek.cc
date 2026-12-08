/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __divdi3_i4=0x08045630 */

static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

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
    NvPsFlags();
    ~NvPsFlags();
    int Reset() __asm__("FUN_08126220");
    int Set(int i, int v) __asm__("FUN_081250c0");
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

    void Reset() __asm__("FUN_08122680");
    int Process(void *a) __asm__("FUN_081229c0");
    int Seek(void *a, long long pos, long long *out) __asm__("FUN_08124240");
};

int CNvMpegPsParser:: Seek(void *a, long long p, long long *out)
{
    long long b = ((long long)info.rate + 7) / 8;
    start = p;
    end = p + b;
    if (end > size) {
        if (size > b)
            start = size - b;
        else
            start = 0;
    }
    if (end > size)
        end = size;
    int r = sink->vt->seek(sink, a, start);
    if (NV_FAILED(r))
        return r;
    flags.Reset();
    xa10 = 0;
    time = NV_TIME_INVALID;
    x194 = 0;
    Reset();
    cur = inbuf;
    cur_data = inbuf;
    cur_end = inbuf + sizeof(inbuf);
    cur_off = 0;
    pos = start;
    time = NV_TIME_INVALID;
    state = 7;
    flags.Set(0, 0);
    flags.Set(1, 0);
    do {
        r = Process(a);
        if (!NV_SUCCEEDED(r) && r != (int)0x80000013)
            break;
        if (time >= 0)
            break;
    } while (pos < end);
    state = 5;
    flags.Set(0, 1);
    flags.Set(1, 1);
    *out = time;
    return 0;
}
