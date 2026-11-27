/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcpy=0x0804524c __divdi3_i4=0x08045630 */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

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

    int Reset() __asm__("FUN_08122680");
    int Process(void *a) __asm__("FUN_081229c0");
    int Seek(void *a, long long pos, long long *out) __asm__("FUN_08124240");
    int GetPos(long long *out) __asm__("FUN_08124460");
    int GetBuffer(int i, unsigned n, int *ok) __asm__("FUN_081244a0");
    int GetCount(long long *out);
    int Put(int type, int idx, const void *src, unsigned n, int has_pts, long long pts, long long dts, int x,
            void *b) __asm__("FUN_08124600");
    int RemoveVideo(unsigned i) __asm__("FUN_081247e0");
    int AddVideo(unsigned i, int type, const NvPsVInfo *p) __asm__("FUN_081248e0");
    int RemoveAudio(unsigned i) __asm__("FUN_081249e0");
    int AddAudio(int i, int x, int y, const NvPsAInfo *p) __asm__("FUN_08124ac0");
    int X5();
    int X7();
    int SetInfo(long long a, unsigned rate, int c, int d) __asm__("FUN_08124c00");
    int Eos();
    int SetX(int v);
    int SetTime(long long t) __asm__("FUN_08124d60");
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
    x194 = 0;
    xa10 = 0;
    time = NV_TIME_INVALID;
    Reset();
    cur = inbuf;
    cur_data = inbuf;
    cur_end = inbuf + sizeof(inbuf);
    cur_off = 0;
    state = 7;
    pos = start;
    time = NV_TIME_INVALID;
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

int CNvMpegPsParser::GetPos(long long *out)
{
    if (xa0c && last >= 0) {
        *out = last;
        return 0;
    }
    return 0x8000000a;
}

int CNvMpegPsParser::GetBuffer(int i, unsigned n, int *ok)
{
    NvPsBuf *b = &bufs[i];
    *ok = 0;
    if (b->data && b->used + n > b->size) {
        int r = sink->vt->deliver(sink, b);
        if (b->used == 0)
            b->busy = 0;
        if (NV_FAILED(r))
            return r;
        b->mem = 0;
        b->data = 0;
        b->size = 0;
        b->used = 0;
        b->busy = 0;
        cur = 0;
        cur_data = 0;
        cur_end = 0;
        cur_off = 0;
    }
    if (!b->mem) {
        int r = sink->vt->alloc(sink, i, n, &b->mem, &b->x24);
        if (NV_FAILED(r))
            return r;
        b->size = n;
        b->pts = NV_TIME_INVALID;
        b->data = b->mem;
        b->used = 0;
        cur_off = 0;
        b->idx = i;
        b->busy = 0;
        b->seq = seq++;
        cur = &bufs[i];
        cur_data = bufs[i].mem;
        cur_end = bufs[i].mem + bufs[i].size;
    }
    *ok = b->data != 0;
    return 0;
}

int CNvMpegPsParser::GetCount(long long *out)
{
    *out = 1;
    return 0;
}

int CNvMpegPsParser::Put(int type, int idx, const void *src, unsigned n, int has_pts, long long pts, long long dts,
                         int x, void *p)
{
    NvPsBuf *b = &bufs[type];
    b->busy = 1;
    if (b->used + n > b->size)
        return 0x8000000a;
    if (has_pts)
        b->pts = pts;
    else if (b->used == 0)
        b->pts = NV_TIME_INVALID;
    b->dts = dts;
    if (x || p != b || b->data + b->used != src)
        memcpy(b->data + b->used, src, n);
    b->used += n;
    b->sub = idx;
    void *s = 0;
    if (type == 0)
        s = &as[idx];
    else if (type == 1)
        s = &vs[idx];
    b->stream = s;
    int r = 0;
    if (b->used == b->size) {
        r = sink->vt->deliver(sink, b);
        if (NV_FAILED(r)) {
            b->used -= n;
            return r;
        }
        b->mem = 0;
        b->data = 0;
        b->busy = 0;
        b->size = 0;
        b->used = 0;
        if (cur == b) {
            cur = 0;
            cur_data = 0;
            cur_end = 0;
            cur_off = 0;
        }
    } else if (cur == b) {
        cur_data = b->data + b->used;
        cur_off = 0;
    }
    return r;
}

int CNvMpegPsParser::RemoveVideo(unsigned i)
{
    int r = 0;
    vdone = 1;
    if (state == 6 && adone) {
        state = 3;
        r = 3;
    }
    if (i == 0xffff) {
        for (unsigned j = 0; j < 8; j++) {
            int t = vt->remove_video(this, j);
            if (t)
                r = t;
        }
        flags.Set(1, 0);
        return r;
    }
    vs[i].valid = 0;
    vs[i].type = 9;
    __builtin_memset(&vs[i].info, 0, sizeof(NvPsVInfo));
    int t = sink->vt->video(sink, &vs[i]);
    if (t)
        r = t;
    return r;
}

int CNvMpegPsParser::AddVideo(unsigned i, int type, const NvPsVInfo *p)
{
    if (i > 7)
        return 0x8000000a;
    int r = 0;
    vdone = 1;
    if (state == 6 && adone) {
        state = 3;
        r = 3;
    }
    if (state != 5)
        flags.Set(1, 0);
    has_video = 1;
    vs[i].valid = 1;
    vs[i].type = type;
    __builtin_memcpy(&vs[i].info, p, sizeof(NvPsVInfo));
    int t = sink->vt->video(sink, &vs[i]);
    if (t)
        r = t;
    return r;
}

int CNvMpegPsParser::RemoveAudio(unsigned i)
{
    int r = 0;
    adone = 1;
    if (state == 6 && vdone) {
        state = 3;
        r = 3;
    }
    if (i == 0xffff) {
        int t = vt->remove_audio(this, 0);
        if (t)
            r = t;
        flags.Set(0, 0);
        return r;
    }
    as[i].valid = 0;
    as[i].type = 0;
    int t = sink->vt->audio(sink, &as[i]);
    if (t)
        r = t;
    return r;
}

int CNvMpegPsParser::AddAudio(int i, int x, int y, const NvPsAInfo *p)
{
    if (i != 0)
        return 0x8000000a;
    int r = 0;
    adone = 1;
    if (state == 6 && vdone) {
        state = 3;
        r = 3;
    }
    if (state != 5)
        flags.Set(0, 0);
    has_audio = 1;
    as[i].valid = 1;
    as[i].type = y ? 2 : 1;
    as[i].x12 = p->x0;
    as[i].x16 = p->x4;
    as[i].x20 = p->x8;
    as[i].x24 = p->x12;
    int t = sink->vt->audio(sink, &as[i]);
    if (t)
        r = t;
    return r;
}

int CNvMpegPsParser::X5()
{
    return 0;
}

int CNvMpegPsParser::X7()
{
    return 0;
}

int CNvMpegPsParser::SetInfo(long long a, unsigned rate, int c, int d)
{
    xa18 = d;
    x9b4 = a;
    info.x0 = c;
    info.rate = rate;
    this->rate = rate;
    if (xa0c) {
        state = 2;
        flags.Set(0, 1);
        flags.Set(1, 1);
    } else
        state = 5;
    int r = sink->vt->info(sink, &info);
    if (state == 5) {
        int t = sink->vt->start(sink);
        if (t)
            r = t;
    }
    return r;
}

int CNvMpegPsParser::Eos()
{
    xa10 = 1;
    if (state == 4) {
        end = pos;
        xa10 = 0;
        return 0;
    }
    if (state == 5 || state == 1)
        return sink->vt->eos(sink);
    return 0;
}

int CNvMpegPsParser::SetX(int v)
{
    x194 = v;
    sink->vt->x48(sink);
    return 0;
}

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
        long long t1 = t0;
        last = time;
        if (time > t1 + 200000 && pos > p0) {
            long long d = pos - p0;
            long long e = time - t1;
            if (d <= 0x10c6f7a0b5dLL)
                rate = d * 8000000 / e;
            else if (time > 8000000)
                rate = d / (e / 8000000);
            else
                rate = 0x7fffffffffffffffLL;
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

NvPsFlags::NvPsFlags()
{
    x36 = 0;
}

NvPsFlags::~NvPsFlags()
{
}

__asm__(".global FUN_08125020\n.set FUN_08125020, _ZN9NvPsFlagsC1Ev\n"
        ".global FUN_08125060\n.set FUN_08125060, _ZN9NvPsFlagsD1Ev");
