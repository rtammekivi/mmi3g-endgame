/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
static const long long NV_TIME_INVALID = (long long)0x8000000000000000ULL;

#define NV_FAILED(r) ((unsigned)(r) >> 31)
#define NV_SUCCEEDED(r) (~(unsigned)(r) >> 31)

__asm__(".set __divdi3, FUN_08045630");

struct NvPsSink;
struct NvPsSinkVt {
    void *v0[3];
    int (*seek)(NvPsSink *s, void *a, long long pos);
};
struct NvPsSink {
    NvPsSinkVt *vt;
};

struct NvPsFlags {
    int x0[9];
    int x36;
    char pad40[0x150];
    int Reset() __asm__("FUN_08126220");
    int Set(int i, int v) __asm__("FUN_081250c0");
};

struct CNvMpegPsParser {
    void *vt;
    NvPsFlags flags;
    char pad17c[20];
    NvPsSink *sink;
    int x194;
    int state;
    void *cur;
    unsigned char inbuf[0x800];
    unsigned char *cur_data;
    unsigned char *cur_end;
    unsigned cur_off;
    int seq;
    int x9b0;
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

    void Reset() __asm__("FUN_08122680");
    int Process(void *a) __asm__("FUN_081229c0");
    int SeekTime(void *a, long long t, long long *out) __asm__("FUN_081235e0");
    void UseInbuf()
    {
        cur = inbuf;
        cur_data = inbuf;
        cur_end = inbuf + sizeof(inbuf);
        cur_off = 0;
    }
    void Restart()
    {
        flags.Reset();
        xa10 = 0;
        time = NV_TIME_INVALID;
        x194 = 0;
        Reset();
        UseInbuf();
    }
};

static inline long long rate_of(long long p, long long sz, long long ls)
{
    return p > 0x10c6f7a0b5dLL ? sz / (ls / 8000000) : sz * 8000000 / ls;
}

int CNvMpegPsParser:: SeekTime(void *a, long long t, long long *out)
{
    int r;

    if (__builtin_expect(!xa0c, 0))
        { return 0x8000000c; }
    if (__builtin_expect(state != 5 && state != 7 && state != 7, 0))
        { return 0x8000001a; }
    long long tm = time;
    long long sz = size;
    long long ls = last;
    long long rt = rate;
    __asm__ ("" : "+r" (rt));
    if (tm > 5000000) {
        long long p = pos;
        __asm__ ("" : "+r" (p));
        if (p > rt * 5 / 8 && t < (tm + ls) / 2) {
            ls = tm;
            sz = p;
            rt = rate_of(sz, sz, ls);
        }
    }
    if (t < ls / 2) {
        rt = rate_of(pos, sz, ls);
        ls = t0;
        sz = 0;
    }
    long long b = (rt + 7) / 8;
    long long q = (t - ls) * b / 1000000;
    if (xa18) {
        start = q + sz;
        end = q + sz;
        if (q + sz > size) {
            start = size - b;
            end = size - b;
            t = last - 1000000;
        }
        if (NV_FAILED(sink->vt->seek(sink, a, start)))
            { return 0x8000000a; }
        Restart();
        *out = pos / rt;
        time = NV_TIME_INVALID;
        pos = start;
        *out = t;
        return 0;
    }
    start = q + sz - b;
    end = q + sz + b;
    if (ls < t && start < sz) {
        start = sz;
        end = sz + b * 5;
    } else if (ls > t && end > sz) {
        end = sz;
        start = sz - b * 5;
    }
    if (end > size - b)
        { end = size; }
    if (start > size - b * 5)
        { start = size - b * 5; }
    if (start < b)
        { start = 0; }
    if (NV_FAILED(sink->vt->seek(sink, a, start)))
        { return 0x8000000a; }
    if (t <= p0 || end <= p0) {
        Restart();
        pos = 0;
        *out = 0;
        return 0;
    }
    flags.Set(0, 0);
    flags.Set(1, 0);
    pos = start;
    time = NV_TIME_INVALID;
    Restart();
    state = 7;
    xa10 = 0;
    do
        r = Process(a);
    while ((NV_SUCCEEDED(r) || r == (int)0x80000013) && !xa10 && time < 0 && pos < end);
    if (time >= 0 && (xa18 || t + 5000000 < time || time + 5000000 < t)) {
        while (time > t && start != 0) {
            end = pos;
            start -= ((time - t - 1) / 1000000 + 5) * b;
            if (start <= 0)
                { start = 0; }
            if (NV_FAILED(sink->vt->seek(sink, a, start)))
                { return 0x8000000a; }
            Restart();
            time = NV_TIME_INVALID;
            pos = start;
            do
                r = Process(a);
            while ((NV_SUCCEEDED(r) || r == (int)0x80000013) && time < 0 && pos < end);
        }
        while (time > 0 && t > time + 1000000 && size > end - b) {
            start = pos + (t - time) * b / 1000000 * 3 / 4;
            end = start + b * 5;
            if (size < end - b) {
                start = size - b * 5;
                end = size;
            }
            if (NV_FAILED(sink->vt->seek(sink, a, start)))
                { return 0x8000000a; }
            Restart();
            pos = start;
            time = NV_TIME_INVALID;
            do
                r = Process(a);
            while ((NV_SUCCEEDED(r) || r == (int)0x80000013) && time < 0 && pos < end);
        }
        if (xa18) {
            x9dc = t;
            end = pos + b * 5;
            state = 8;
            if (end > size)
                { end = size; }
            do
                r = Process(a);
            while ((NV_SUCCEEDED(r) || r == (int)0x80000013) && time < t && pos < end);
        }
    }
    state = 5;
    flags.Set(0, 1);
    flags.Set(1, 1);
    if (time < 0 || (r < 0 && r != (int)0x80000013))
        { return 0x8000000a; }
    *out = time;
    return 0;
}
