/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c memcpy=0x0804524c memmove=0x080450d8 */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern struct nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_trace_guard __asm__("d_0838079c");

extern "C" {
int atexit(void (*fn)(void));
void *_Znaj(unsigned int n);
void *memcpy(void *d, const void *s, unsigned int n);
void *memmove(void *d, const void *s, unsigned int n);
}

__asm__(".set __divdi3, FUN_08045630");

void nv_ps_trace_tcf(void) __asm__("FUN_08128520");
void nv_trace_nop(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");

extern const char s_bad_start[] __asm__("s_082b2544");
extern const char s_bad_resync[] __asm__("s_082b258c");
extern const char s_empty[] __asm__("s_082b25b4");
extern const char s_none[] __asm__("s_082b25b8");
extern const char s_pes_end[] __asm__("s_082b25c0");
extern const char s_es_time[] __asm__("s_082b2604");
extern const char s_es[] __asm__("s_082b2638");
extern const char s_bad_state[] __asm__("s_082b2660");

static inline struct nv_trace *nv_trace_get(void)
{
    if (__builtin_expect(nv_trace_guard == 0, 0)) {
        struct nv_trace *t = &nv_trace_obj;
        t->x0 = 1;
        t->x4 = 0;
        t->level = 3;
        t->size = 0x2000;
        t->buf = (char *)_Znaj(0x2000);
        nv_trace_guard = 1;
        atexit(nv_ps_trace_tcf);
    }
    return &nv_trace_obj;
}

static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

static const long long NV_TIME_INVALID = (long long)0x8000000000000000ULL;

struct NvPsOwner;
struct NvPsOwner {
    virtual int begin(int id, unsigned n, int *ok);
    virtual void base(long long *t);
    virtual void _p2();
    virtual void _p3();
    virtual void _p4();
    virtual void _p5();
    virtual void _p6();
    virtual void _p7();
    virtual void _p8();
    virtual void _p9();
    virtual void eos();
    virtual void error(int code);
};

struct NvMpegPsStreamParser {
    long long x0;
    unsigned limit;
    int x12;
    int x16;
    int x20;
    unsigned char id0[3];
    unsigned char id1[3];
    unsigned char id2[3];
    NvPsOwner *owner;
    unsigned need;
    char *buf;
    long size;
    int x52;
    long long x56;
    int x64;
    int state;
    unsigned remain;
    unsigned x76;
    int mode;
    int x84;
    char *start;
    char *end;
    char *cur;
    char local[128];
    unsigned cnt;
    int x0e8;
    int x0ec;
    int x0f0[3];
    int x0fc[3];
    int en[3];
    unsigned misses;
    unsigned x118;
    char *pkt;
    int code;
    unsigned short len;
    unsigned char hdrlen;
    int x128;
    long long x12c;
    int x134;
    long long x138;
    int x140;
    int x144;
    int x148;
    long long x14c;
    long long x154;
    int x15c;
    long long x160;
    int x168;
    long long pos;
    long long x174;
    long long x17c;
    long long x184;

    int SetPosition(long long t) __asm__("FUN_08125480");
    int Sync() __asm__("FUN_081255c0");
    int Payload(unsigned char id, char *p, unsigned n, unsigned a, unsigned b) __asm__("FUN_08125d00");
    int Skip() __asm__("FUN_081260a0");
    int Deliver(char *p, unsigned n) __asm__("FUN_08126160");
    int ParseCur() __asm__("FUN_081263e0");
    int ParseBuffered() __asm__("FUN_08126560");
    int Audio() __asm__("FUN_08126f40");
    int Private() __asm__("FUN_08127a40");
    int Video() __asm__("FUN_08128140");
    int Find() __asm__("FUN_08128560");
    int PackHeader() __asm__("FUN_08128720");
    int SystemHeader() __asm__("FUN_08128c40");
    int Pes(int priv) __asm__("FUN_08129120");
    long long Time()
    {
        long long t = x12c * 100 / 9;
        return t >= x174 ? x17c + (t - x174) : 0;
    }
};

int NvMpegPsStreamParser:: ParseBuffered()
{
    int r = 0;
    switch (state) {
    case 2:
        r = Sync();
        if (__builtin_expect(r < 0, 1)) {
            if (r != (int)0x80000013)
                { state = 3; }
            return 0;
        }
        state = 1;
    case 1:
    parse:
        if (cnt - 1 < 127) {
            unsigned n = size;
            if (n > 128 - cnt)
                { n = 128 - cnt; }
                __asm__ ("" : "+r" (n));
            memcpy(local + cnt, buf, n);
            cur = local;
            start = local;
            end = local + cnt + n;
        }
        while (r != 3 && cur < end && !x0ec) {
            r = Find();
            if (!x0ec && NV_SUCCEEDED(r)) {
                switch (code & 0xff) {
                case 0xba:
                    r = PackHeader();
                    break;
                case 0xb9:
                    cnt = 0;
                    len = 0;
                    x0ec = 1;
                    end = buf;
                    start = buf;
                    cur = buf;
                    owner->eos();
                    nv_trace_nop(nv_trace_get(), 4, s_pes_end, code, x52, len - hdrlen, (unsigned)x56,
                                 x128 ? s_empty : s_none, x128 ? Time() : 0);
                    break;
                case 0xbb:
                    r = SystemHeader();
                    break;
                case 0xbd:
                    r = Private();
                    break;
                case 0xc0: case 0xc1: case 0xc2: case 0xc3: case 0xc4: case 0xc5: case 0xc6: case 0xc7:
                case 0xd0: case 0xd1: case 0xd2: case 0xd3: case 0xd4: case 0xd5: case 0xd6: case 0xd7:
                    x140 = code & 7;
                    r = Audio();
                    break;
                case 0xe0:
                    x140 = 0;
                    r = Video();
                    break;
                default:
                    r = 0x8000000a;
                    break;
                case 0xbc:
                case 0xbe:
                case 0xbf:
                case 0xf0:
                case 0xf1:
                case 0xff:
                    r = Pes(1);
                    if (NV_SUCCEEDED(r))
                        { Skip(); }
                    break;
                }
            }
            if (r == (int)0x80000013 || r == (int)0x80000012) {
                if (!x0ec && !cnt && end != cur && (int)(end - cur) <= 127) {
                    cnt = end - cur;
                    memcpy(local, cur, cnt);
                    cur = end;
                } else if (!x0ec && cnt && cur == start && cnt + size <= 127) {
                    cnt += size;
                    start = buf;
                    end = buf + size;
                    cur = end;
                } else if (cnt) {
                    unsigned d = cur - start;
                    if (d >= cnt) {
                        d -= cnt;
                        start = buf;
                        end = buf + size;
                        cur = buf + d;
                        __asm__ ("" : "+r" (cur));
                        cnt = 0;
                    }
                }
                break;
            }
            if (__builtin_expect(NV_FAILED(r), 1)) {
                nv_trace_nop(nv_trace_get(), 1, s_bad_start, code, x52);
                cur++;
                if (end <= cur) {
                    state = 2;
                    return 0;
                }
                int rs = Sync();
                if (NV_FAILED(rs)) {
                    if (rs != (int)0x80000013) {
                        nv_trace_nop(nv_trace_get(), 1, s_bad_resync);
                        cur = start;
                        __asm__ ("" : "+r" (cur));
                        end = start;
                    }
                    state = 2;
                    return 0;
                }
            }
            if (cnt) {
                unsigned d = cur - start;
                if (d >= cnt) {
                    d -= cnt;
                    *(volatile __typeof__(start) *)&start = buf;
                    *(volatile __typeof__(cnt) *)&cnt = 0;
                    end = buf + size;
                    cur = buf + d;
                } else {
                    cnt -= d;
                    memmove(local, local + d, cnt);
                }
            }
        }
        if (r != (int)0x80000013 && r != 3)
            { return r; }
        return 0;
    case 3:
        r = ParseCur();
        if (r == (int)0x80000013)
            { return 0; }
        if (r < 0) {
            x118 += size;
            if (x118 > limit) {
                owner->error(0x8000001b);
                return 0x8000000a;
            }
            return 0;
        }
        state = 1;
        goto parse;
    case 4:
        r = Deliver(cur, remain);
        if (r != 3)
            { state = 1; }
        goto parse;
    case 5:
    case 6:
    case 7:
        r = Payload(state - 5, cur, remain, 0, 0);
        if (NV_SUCCEEDED(r) && !remain)
            { state = 1; }
        if (__builtin_expect(r < 0, 1) && r != (int)0x80000013)
            { return r; }
        if (remain) {
            int ok;
            r = owner->begin(state - 5, remain, &ok);
            if (r < 0 && r != (int)0x80000013)
                { return r; }
        }
        return 3;
    case 8:
    case 9:
    case 10: {
        if (x128)
            { SetPosition(NV_TIME_INVALID); }
        if (!x17c)
            { owner->base(&x17c); }
        unsigned char id = state - 8;
        if (!x56) {
            x12c = NV_TIME_INVALID;
            x17c = 1000;
            x128 = 0;
        }
        nv_trace_nop(nv_trace_get(), 4, x128 ? s_es_time : s_es, id, x52, end - cur, (unsigned)x56,
                     (long)(Time() / 1000));
        if (end == cur)
            { return 0; }
        r = Payload(id, cur, end - cur, 0, 0);
        if (r != (int)0x80000013)
            { return r; }
        return 3;
    }
    default:
        nv_trace_nop(nv_trace_get(), 1, s_bad_state);
        state = 1;
        __asm__ ("" : "+r" (state));
        __asm__ ("" : "+r" (state));
        goto parse;
    }
}
