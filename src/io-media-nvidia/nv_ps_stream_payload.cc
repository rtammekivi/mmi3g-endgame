/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc atexit=0x08045b1c */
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
}

__asm__(".set __divdi3, FUN_08045630");

void nv_ps_trace_tcf(void) __asm__("FUN_08128520");
void nv_trace_nop(struct nv_trace *t, int level, const char *fmt, ...) __asm__("FUN_080acae0");
const char *nv_error_string(int hr) __asm__("FUN_080bbbc0");

extern const char s_payload[] __asm__("s_082b2470");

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

struct NvPsOwner;
struct NvPsOwnerVt {
    int (*begin)(NvPsOwner *s, int id, unsigned n, int *ok);
    void *v1;
    int (*data)(NvPsOwner *s, int id, int a, char *p, unsigned n, int has_ts, long long ts, long long t2, int cont,
                int x);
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

    int Payload(unsigned char id, char *p, unsigned n, unsigned a, unsigned b) __asm__("FUN_08125d00");
};

int NvMpegPsStreamParser:: Payload(unsigned char id, char *p, unsigned n, unsigned a, unsigned b)
{
    if (b)
        x76 = b;
    unsigned len = x76;
    int ok = 0;
    if (len == 0)
        len = n;
    int r = owner->vt->begin(owner, id, len - a, &ok);
    if (__builtin_expect(NV_FAILED(r), 0))
        return r;
    if (!ok)
        return 0x80000013;
    if (len >= a && cnt && (unsigned)(p - local) + a >= cnt) {
        start = buf;
        end = buf + size;
        p = buf + (p - local) + a - cnt;
        if (a >= x76)
            x76 = 0;
        else
            x76 -= a;
        len -= a;
        n -= a;
        a = 0;
        cnt = 0;
    }
    if (p + len > end)
        len = end - p;
    remain = n - len;
    if (remain) {
        if (state == 1)
            state = id + 5;
        need = p + n - end;
    }
    if (len > a) {
        bool first = start == buf || !n;
        int has_ts = 0;
        if (x76 == 0 && x128)
            has_ts = 1;
        long long t = x12c * 100 / 9;
        long long ts = t >= x174 ? x17c + (t - x174) : 0;
        r = owner->vt->data(owner, id, x140, p + a, len - a, has_ts, has_ts ? ts : 0, x160, !first,
                            first ? x64 : 0);
        if (NV_FAILED(r)) {
            if (state == 1)
                state = id + 5;
            remain += len - a;
            if (cur < p + a)
                cur += a;
            if (x76 >= a)
                x76 -= a;
            else
                x76 = 0;
            nv_trace_nop(nv_trace_get(), 4, s_payload, r, nv_error_string(r), x52, a, remain);
            return r;
        }
        if (has_ts)
            x128 = 0;
        if (len >= x76)
            x76 = 0;
        else
            x76 -= len;
    }
    if (cur < p + len)
        cur = p + len;
    return remain ? 3 : 0;
}
