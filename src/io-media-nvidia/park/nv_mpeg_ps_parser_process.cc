/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
static const long long NV_TIME_INVALID = (long long)0x8000000000000000ULL;
static const long long NV_TIME_MAX = 0x7fffffffffffffffLL;

#define NV_FAILED(r) ((unsigned)(r) >> 31)
#define NV_SUCCEEDED(r) (~(unsigned)(r) >> 31)
#define NV_SUCCEEDED_E(r) __builtin_expect(~(unsigned)(r) >> 31, 1)

__asm__(".set __divdi3, FUN_08045630");

struct NvPsSink;
struct NvPsSinkVt {
    void *v0[3];
    int (*seek)(NvPsSink *s, void *a, long long pos);
    int (*read)(NvPsSink *s, void *a, unsigned n, unsigned char *dst);
    int (*at_end)(NvPsSink *s, void *a);
    void *v6[4];
    int (*start)(NvPsSink *s);
    int (*eos)(NvPsSink *s);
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
    int GetNeed(unsigned *out) __asm__("FUN_08125180");
    int Feed(unsigned char *b, unsigned n, unsigned *used, long long off, void *cur, int seq) __asm__("FUN_08125200");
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
    int GetSize(void *a) __asm__("FUN_081228c0");
    int Process(void *a) __asm__("FUN_081229c0");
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
        x194 = 0;
        xa10 = 0;
        time = NV_TIME_INVALID;
        Reset();
        UseInbuf();
    }
};

int CNvMpegPsParser:: Process(void *a)
{
    __asm__ ("" : "+r" (a));
    unsigned n = 0;
    __asm__ ("" : "+m" (n));
    __asm__ ("" : "+r" (n));
    int r = 0;
    unsigned used = 0;

    if (!sink)
        { return 0x8000000a; }
    if (x194 < 0)
        { return x194; }
    if (pos < cur_off)
        { pos = cur_off; }
    if (pos == 0 || xa0c)
        if (NV_FAILED(sink->vt->seek(sink, a, pos)))
            { xa0c = 0; }
    if (state == 1 && pos == 0 && GetSize(a) < 0)
        { xa0c = 0; }
    while (!xa10) {
        if (!cur || !cur_data || cur_data >= cur_end)
            { UseInbuf(); }
        switch (state) {
        case 2:
            if (xa0c && GetSize(a) >= 0) {
                if (!xa18 && pos < size && !(rate > 1 && pos > rate / 2))
                    { break; }
                if (!xa18 && NV_SUCCEEDED_E(sink->vt->seek(sink, a, 0))) {
                    Restart();
                    pos = 0;
                    flags.Set(0, 1);
                    flags.Set(1, 1);
                    Restart();
                    pos = 0;
                }
                xa18 = 1;
                t0 = 0;
                p0 = 0;
                if (rate == 0) {
                    xa0c = 0;
                    last = NV_TIME_MAX;
                } else if (size == 0)
                    { last = size; }
                else if (size > 0x10c6f7a0b5dLL)
                    { last = size / rate * 8000000; }
                else
                    { last = (size * 8000000 - 1) / rate + 1; }
            }
            state = 5;
            r = sink->vt->start(sink);
            break;
        case 3:
            if (!xa0c || NV_FAILED(GetSize(a))) {
                state = 5;
                r = sink->vt->start(sink);
                break;
            }
            start = size - rate / 16;
            if (start > size - 2048)
                { start = size - 2048; }
            if (start < x9b4)
                { start = 0; }
            if (NV_SUCCEEDED(sink->vt->seek(sink, a, start))) {
                Restart();
                pos = start;
                end = size;
                flags.Set(0, 0);
                flags.Set(1, 0);
                state = 4;
            } else
                { state = 5; }
            break;
        case 4:
            if (cur_off)
                { break; }
            if (pos < end)
                { break; }
            if (last < 0) {
                if (rate > start / 80 + x9b4) {
                    last = start * 1000000 / (rate / 8);
                    end = start;
                }
            }
            if (last < 0 && xa0c) {
                long long q = (rate * 5 - 1) / 16 + 1;
                if (start > size - q)
                    { end = size; }
                else
                    { end = (end + start) / 2; }
                start = end - q;
                if (start < rate / 8 + x9b4) {
                    start = 0;
                    if (q > size)
                        { end = size; }
                    else
                        { end = q; }
                }
                if (!NV_SUCCEEDED_E(sink->vt->seek(sink, a, start)))
                    { return 0x8000000a; }
                Restart();
                end = size;
                pos = start;
                break;
            }
            state = 5;
            r = sink->vt->seek(sink, a, 0);
            if (NV_FAILED(r))
                { return r; }
            Restart();
            size = end;
            pos = 0;
            flags.Set(0, 1);
            flags.Set(1, 1);
            r = sink->vt->start(sink);
            break;
        case 7:
            if (time > 0)
                { return 3; }
            if (!cur_off && pos >= end)
                { return 1; }
            break;
        case 8:
            if (time >= x9dc)
                { return 3; }
            if (!cur_off && pos >= end)
                { return 1; }
            break;
        }
        if (r)
            { return r; }
        if (x194 < 0)
            { return x194; }
        r = flags.GetNeed(&n);
        if (NV_SUCCEEDED(r) && n) {
            unsigned avail = cur_end - (cur_data + cur_off);
            __asm__ ("" : "+m" (avail));
            if (n > avail || (state != 5 && state != 1))
                { n = avail; }
                __asm__ ("" : "+r" (n));
            if (n) {
                r = sink->vt->at_end(sink, a);
                if (r) {
                    if (pos + n > size) {
                        if (state == 5 || state == 1) {
                            xa10 = 1;
                            return sink->vt->eos(sink);
                        }
                        if (state == 6) {
                            state = 3;
                            return 3;
                        }
                        pos = size;
                        r = 0;
                        continue;
                    }
                    return r;
                }
            }
        }
        if (NV_SUCCEEDED(r) && n) {
            r = sink->vt->read(sink, a, n, cur_data + cur_off);
            if (NV_SUCCEEDED(r)) {
                pos += n;
                cur_off += n;
            }
        }
        if (NV_SUCCEEDED(r)) {
            unsigned char *d = cur_data;
            used = 0;
            r = flags.Feed(d, cur_off, &used, pos - cur_off, cur, seq);
            if (!cur || !cur_data || cur_data + used >= cur_end)
                { UseInbuf(); }
            else if (cur_data == d && cur_off) {
                if (cur_off > used) {
                    cur_data += used;
                    cur_off -= used;
                } else {
                    cur_off = 0;
                    cur_data = inbuf;
                    cur = inbuf;
                    cur_end = inbuf + sizeof(inbuf);
                }
            }
        }
        if (r)
            { return r; }
    }
    return r;
}
