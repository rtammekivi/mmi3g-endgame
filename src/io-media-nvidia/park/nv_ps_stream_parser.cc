/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c memcpy=0x0804524c memset=0x08045954 */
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
void *memset(void *d, int c, unsigned int n);
}

__asm__(".set __divdi3, FUN_08045630");

void nv_ps_trace_tcf(void) __asm__("FUN_08128520");
void nv_trace_nop(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");

extern const char s_enable[] __asm__("s_082b2400");
extern const char s_disabled[] __asm__("s_082b2408");
extern const char s_enable_fmt[] __asm__("s_082b2414");
extern const char s_position[] __asm__("s_082b2438");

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
struct NvPsOwnerVt {
    void *v[11];
    int (*error)(NvPsOwner *s, int code);
    int (*position)(NvPsOwner *s, long long t);
};
struct NvPsOwner {
    NvPsOwnerVt *vt;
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
    unsigned size;
    int x52;
    int x56;
    int x60;
    int x64;
    int state;
    unsigned remain;
    int x76;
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
    int x118;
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

    int Open(NvPsOwner *s) __asm__("FUN_08125080");
    int Nop() __asm__("FUN_081250a0");
    int Enable(int idx, int on) __asm__("FUN_081250c0");
    int GetNeed(unsigned *out) __asm__("FUN_08125180");
    int Feed(char *b, unsigned n, unsigned *used, int a4, int a5, int a6, int a7) __asm__("FUN_08125200");
    int Init() __asm__("FUN_081252e0");
    void ResetTimes() __asm__("FUN_08125420");
    int SetPosition(long long t) __asm__("FUN_08125480");
    int Sync() __asm__("FUN_081255c0");
    int Parse() __asm__("FUN_08125820");
    int ParseBuffered() __asm__("FUN_08126560");
    int Find() __asm__("FUN_08128560");
    unsigned HeaderSize() { return x148 == 2 ? 9 : 7; }
    void SaveTail()
    {
        cnt = end - cur;
        if (__builtin_expect(cnt < 3 && end > start + 3, 0))
            cnt = 3;
        memcpy(local, end - cnt, cnt);
        cur = end;
    }
};

int NvMpegPsStreamParser:: Open(NvPsOwner *s)
{
    owner = s;
    return Init();
}

int NvMpegPsStreamParser:: Nop()
{
    return 0;
}

int NvMpegPsStreamParser:: Enable(int idx, int on)
{
    if ((unsigned char)idx > 2)
        return 0x8000000a;
    en[idx] = on;
    nv_trace_nop(nv_trace_get(), 4, s_enable_fmt, on ? s_enable : s_disabled, idx);
    return 0;
}

int NvMpegPsStreamParser:: GetNeed(unsigned *out)
{
    if (x144 != 1) {
        *out = 0x800;
        return 0;
    }
    if (need == 0 && remain == 0 && state == 1 && cur + HeaderSize() >= end)
        *out = HeaderSize();
    else
        *out = need;
    return 0;
}

int NvMpegPsStreamParser:: Feed(char *b, unsigned n, unsigned *used, int a4, int a5, int a6, int a7)
{
    need = 0;
    x64 = a6;
    x52 = a7;
    x56 = a4;
    x60 = a5;
    buf = b;
    size = n;
    if (start != local || cur >= end) {
        start = b;
        cur = b;
        end = b + n;
    }
    int r = !mode ? Parse() : ParseBuffered();
    if (cur == end)
        *used = n;
    else if (start == local)
        *used = 0;
    else
        *used = cur - start;
    return r;
}

int NvMpegPsStreamParser:: Init()
{
    state = 1;
    mode = 0;
    x84 = 0;
    remain = 0;
    x76 = 0;
    cur = 0;
    end = 0;
    start = 0;
    buf = 0;
    x64 = 0;
    size = 0;
    x0e8 = 0;
    pkt = 0;
    cnt = 0;
    x140 = 0;
    memset(local, 0, sizeof(local));
    len = 0;
    hdrlen = 0;
    x138 = 0;
    pos = NV_TIME_INVALID;
    x12c = 0;
    x14c = 0;
    x154 = 0;
    x160 = 0;
    x0 = 0;
    x174 = 0;
    x17c = 0;
    x184 = 0;
    need = 6;
    code = 0;
    x128 = 0;
    x134 = 0;
    x0ec = 0;
    misses = 0;
    x118 = 0;
    x144 = 0;
    x148 = 0;
    x15c = 0;
    x168 = 0;
    limit = 0;
    for (unsigned char i = 0; i < 3; i++) {
        en[i] = i != 2;
        x0f0[i] = i == 2;
        id0[i] = 0xff;
        id1[i] = 0xff;
        id2[i] = 0xff;
        x0fc[i] = 0;
    }
    x12 = 12;
    x16 = 9;
    x20 = 13;
    return 0;
}

void NvMpegPsStreamParser:: ResetTimes()
{
    x14c = 1;
    x154 = 0;
    x15c = 0;
    x174 = 1;
    x128 = 0;
    x12c = NV_TIME_INVALID;
    x17c = 0;
    x184 = 0;
}

int NvMpegPsStreamParser:: SetPosition(long long t)
{
    if (t <= pos && pos != NV_TIME_INVALID)
        return 0;
    pos = t;
    nv_trace_nop(nv_trace_get(), 4, s_position, (long)(t / 1000), (unsigned)(t % 1000));
    return owner->vt->position(owner, t);
}

int NvMpegPsStreamParser:: Sync()
{
    int r = 0;
    code = 0;
    if (cnt - 1 < 127) {
        unsigned n = size;
        if (n > 128 - cnt)
            n = 128 - cnt;
        memcpy(local + cnt, buf, n);
        if (__builtin_expect(cnt + n < 64, 0)) {
            cnt += n;
            need = 64 - cnt;
            return 0x80000013;
        }
        start = local;
        end = local + cnt + n;
        if (cur < start || cur >= end)
            cur = start;
        while (__builtin_expect(cur + 4 <= end, 1)) {
            r = Find();
            if (!NV_FAILED(r))
                break;
            cur++;
        }
        if ((unsigned)(cur - start) >= cnt) {
            unsigned d = cur - start - cnt;
            start = buf;
            cnt = 0;
            end = buf + size;
            cur = buf + d;
        }
        if (NV_SUCCEEDED(r))
            return r;
    }
    if (__builtin_expect(cur + 4 > end, 0)) {
        SaveTail();
        need = 64;
        return 0x80000013;
    }
    while (cur + 4 <= end) {
        r = Find();
        if (!NV_FAILED(r) || r == (int)0x80000013)
            break;
        cur++;
    }
    if (!NV_FAILED(r) && cur + 4 <= end) {
        misses = 0;
        return r;
    }
    if (cur < end)
        SaveTail();
    if (size * ++misses > limit) {
        owner->vt->error(owner, 0x8000001b);
        return 0x8000000a;
    }
    return r;
}
