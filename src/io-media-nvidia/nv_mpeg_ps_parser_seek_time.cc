/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static const long long NV_TIME_INVALID = (long long)0x8000000000000000ULL;
static const long long NV_TIME_MAX = 0x7fffffffffffffffLL;

static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

__asm__(".set __divdi3_i4, FUN_08045630");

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
    if (p < NV_TIME_MAX / 8000000)
        return sz * 8000000 / ls;
    return sz / (ls / 8000000);
}

int CNvMpegPsParser:: SeekTime(void *a, long long t, long long *out)
{
    int r;

    if (!xa0c)
        return 0x8000000c;
    if (state != 5 && state != 7 && __builtin_expect(state != 7, 0))
        return 0x8000001a;
    long long ls = last;
    long long sz = size;
    long long rt = rate;
    if (time > 5000000 && pos > rt * 5 / 8 && t < (time + ls) / 2) {
        ls = time;
        sz = pos;
        rt = rate_of(sz, sz, ls);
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
        end = start;
        if (start > size) {
            start = size - b;
            end = start;
            t = last - 1000000;
        }
        if (__builtin_expect(NV_FAILED(sink->vt->seek(sink, a, start)), 0))
            return 0x8000000a;
        Restart();
        *out = pos / rt;
        pos = start;
        time = NV_TIME_INVALID;
        *out = t;
        return 0;
    }
    start = q + sz - b;
    end = q + sz + b;
    if (ls < t && start < sz) {
        start = sz;
        end = sz + b * 5;
    } else if (ls > t && end > sz) {
        start = sz - b * 5;
        end = sz;
    }
    if (end > size - b)
        end = size;
    if (start > size - b * 5)
        start = size - b * 5;
    if (start < b)
        start = 0;
    if (__builtin_expect(NV_FAILED(sink->vt->seek(sink, a, start)), 0))
        return 0x8000000a;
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
    do {
        xa10 = 0;
        r = Process(a);
    } while ((NV_SUCCEEDED(r) || r == (int)0x80000013) && !xa10 && time < 0 && pos < end);
    if (time >= 0 && (xa14 || t + 5000000 < time || time + 5000000 < t)) {
        while (time > t && start != 0) {
            end = pos;
            start -= b * ((time - t - 1) / 1000000 + 5);
            if (start <= 0)
                start = 0;
            if (__builtin_expect(NV_FAILED(sink->vt->seek(sink, a, start)), 0))
                return 0x8000000a;
            Restart();
            pos = start;
            time = NV_TIME_INVALID;
            do
                r = Process(a);
            while ((NV_SUCCEEDED(r) || r == (int)0x80000013) && time < 0 && pos < end);
        }
        while (time > 0 && t > time + 1000000 && end < size - b) {
            start = pos + b * (t - time) / 1000000 * 3 / 4;
            end = start + b * 5;
            if (end > size - b) {
                start = size - b * 5;
                end = size;
            }
            if (__builtin_expect(NV_FAILED(sink->vt->seek(sink, a, start)), 0))
                return 0x8000000a;
            Restart();
            pos = start;
            time = NV_TIME_INVALID;
            do
                r = Process(a);
            while ((NV_SUCCEEDED(r) || r == (int)0x80000013) && time < 0 && pos < end);
        }
        if (xa14) {
            state = 8;
            x9dc = t;
            end = pos + b * 5;
            if (end > size)
                end = size;
            do
                r = Process(a);
            while ((NV_SUCCEEDED(r) || r == (int)0x80000013) && time < t && pos < end);
        }
    }
    state = 5;
    flags.Set(0, 1);
    flags.Set(1, 1);
    if (time < 0 || (NV_FAILED(r) && r != (int)0x80000013))
        return 0x8000000a;
    *out = time;
    return 0;
}
